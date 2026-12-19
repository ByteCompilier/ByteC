
const fs = require('fs');
const path = require('path');

function cleanLine(line) {
    return line.replace(/;.*/, '').trim();
}

function parseInclude(line) {
    const match = cleanLine(line).match(/^INCLUDE\s+(.+)$/i);
    if (!match) return null;

    let filePath = match[1].trim();

    if (
        (filePath.startsWith('"') && filePath.endsWith('"')) ||
        (filePath.startsWith("'") && filePath.endsWith("'"))
    ) {
        filePath = filePath.slice(1, -1);
    }

    return filePath;
}

function analyzeSource(source) {
    const labels = new Set();
    const functions = new Set();

    let currentLabel = null;
    let hasRet = false;

    function finishLabel() {
        if (currentLabel !== null && hasRet) {
            functions.add(currentLabel);
        }
    }

    for (const originalLine of source.split(/\r?\n/)) {
        const line = cleanLine(originalLine);

        const labelMatch = line.match(
            /^:\s+([a-zA-Z_][a-zA-Z0-9_]*)$/
        );

        if (labelMatch) {
            finishLabel();

            currentLabel = labelMatch[1];
            labels.add(currentLabel);
            hasRet = false;
            continue;
        }

        if (/^RET(?:\s|$)/i.test(line)) {
            hasRet = true;
        }
    }

    finishLabel();

    return { labels, functions };
}

function findActiveModules(source) {
    const modules = new Set();

    for (const originalLine of source.split(/\r?\n/)) {
        const line = cleanLine(originalLine);

        const match = line.match(
            /^MODULE\s+([a-zA-Z_][a-zA-Z0-9_]*)$/i
        );

        if (match) {
            modules.add(match[1].toLowerCase());
        }
    }

    return modules;
}

async function collectIncludedData(source, workingDirectory, visited) {
    const result = {
        labels: new Set(),
        functions: new Set()
    };

    const parsed = analyzeSource(source);

    for (const name of parsed.labels) {
        result.labels.add(name);
    }

    for (const name of parsed.functions) {
        result.functions.add(name);
    }

    for (const originalLine of source.split(/\r?\n/)) {
        const includePath = parseInclude(originalLine);
        if (!includePath) continue;

        const fullPath = path.resolve(workingDirectory, includePath);

        if (visited.has(fullPath)) continue;
        visited.add(fullPath);

        try {
            const includedSource = await fs.promises.readFile(
                fullPath,
                'utf8'
            );

            const includedData = await collectIncludedData(
                includedSource,
                workingDirectory,
                visited
            );

            for (const name of includedData.labels) {
                result.labels.add(name);
            }

            for (const name of includedData.functions) {
                result.functions.add(name);
            }
        } catch (error) {
            console.warn(
                `[ByteC] Cannot read INCLUDE: ${fullPath}`,
                error.message
            );
        }
    }

    return result;
}

async function analyzeProject(document, workingDirectory) {
    const mainSource = document.getText();

    const visited = new Set();

    if (document.uri.scheme === 'file') {
        visited.add(path.resolve(document.uri.fsPath));
    }

    // Only MODULE declarations in the main file activate modules.
    const modules = findActiveModules(mainSource);

    // Functions and labels are collected from the main file and INCLUDE files.
    const data = await collectIncludedData(
        mainSource,
        workingDirectory,
        visited
    );

    return {
        labels: data.labels,
        functions: data.functions,
        modules
    };
}

module.exports = {
    analyzeProject
};
