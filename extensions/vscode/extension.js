const vscode = require('vscode');
const path = require('path');

const { analyzeProject } = require('./functionAnalyzer');

const instructions = [
    'MOV', 'ADD', 'SUB', 'MUL', 'DIV', 'MOD',
    'NEG', 'PR', 'JMP', 'JIT', 'JIF', 'CMP',
    'INC', 'DEC', 'PUSH', 'POP', 'STACK_SIZE', 'INT', 'VAR_GET', 'VAR_PUT', 'CALL', 'RET', 'ARG',
    'INCLUDE', 'MODULE', 'IN', 'PRINTSTR', 'WARNING', 'ERROR'
];

const audioInstructions = [
    'AUDIO_INIT', 'AUDIO_CLOSE', 'AUDIO_READY',
    'AUDIO_VOLUME', 'AUDIO_GET_VOLUME',
    'AUDIO_LOAD_WAVE', 'AUDIO_UNLOAD_WAVE',
    'AUDIO_IS_WAVE_VALID', 'AUDIO_WAVE_CROP',
    'AUDIO_LOAD_SOUND', 'AUDIO_LOAD_SOUND_FROM_WAVE',
    'AUDIO_LOAD_SOUND_ALIAS', 'AUDIO_UNLOAD_SOUND',
    'AUDIO_UNLOAD_SOUND_ALIAS', 'AUDIO_IS_SOUND_VALID',
    'AUDIO_EXPORT_WAVE', 'AUDIO_EXPORT_WAVE_AS_CODE',
    'AUDIO_PLAY_SOUND', 'AUDIO_STOP_SOUND',
    'AUDIO_PAUSE_SOUND', 'AUDIO_RESUME_SOUND',
    'AUDIO_IS_SOUND_PLAYING', 'AUDIO_SET_SOUND_VOLUME',
    'AUDIO_SET_SOUND_PITCH', 'AUDIO_SET_SOUND_PAN'
];

const ffiInstructions = ['LOAD_FFI', 'CALL_FFI', 'FREE_FFI'];

const modules = ['audio', 'ffi'];
const registers = ['a', 'b', 'c', 'd', 'e', 'ZS'];

function makeItem(name, kind, detail, range) {
    const item = new vscode.CompletionItem(name, kind);
    item.detail = detail;
    item.insertText = name;

    if (range) {
        item.range = range;
    }

    return item;
}

function startsWithPrefix(name, prefix) {
    return name.toLowerCase().startsWith(prefix.toLowerCase());
}

function activate(context) {
    const provider = vscode.languages.registerCompletionItemProvider(
        { language: 'bytec' },

        {
            async provideCompletionItems(document, position) {
                console.log('[ByteC] Completion provider called');
                const line = document.lineAt(position.line).text;
                const linePrefix = line.slice(0, position.character);

                const wordRange = document.getWordRangeAtPosition(
                    position,
                    /[A-Za-z_][A-Za-z0-9_]*/
                );

                const prefix = wordRange
                    ? document.getText(wordRange)
                    : '';

                const workspaceFolder =
                    vscode.workspace.getWorkspaceFolder(document.uri);

                const workingDirectory = workspaceFolder
                    ? workspaceFolder.uri.fsPath
                    : path.dirname(document.uri.fsPath);

                const data = await analyzeProject(
                    document,
                    workingDirectory
                );
                console.log('[ByteC] Active modules:', [...data.modules]);
                console.log('[ByteC] Audio enabled:', data.modules.has('audio'));

                // CALL: suggest only functions.
                if (/^\s*CALL\s+[A-Za-z_]*$/i.test(linePrefix)) {
                    return [...data.functions]
                        .filter(name => startsWithPrefix(name, prefix))
                        .map(name => makeItem(
                            name,
                            vscode.CompletionItemKind.Function,
                            'ByteC function',
                            wordRange
                        ));
                }

                // JMP, JIF, JIT: suggest only labels.
                if (/^\s*(?:JMP|JIF|JIT)\s+[A-Za-z_]*$/i.test(linePrefix)) {
                    return [...data.labels]
                        .filter(name => startsWithPrefix(name, prefix))
                        .map(name => makeItem(
                            name,
                            vscode.CompletionItemKind.Reference,
                            'ByteC label',
                            wordRange
                        ));
                }

                // MODULE: suggest known module names.
                if (/^\s*MODULE\s+[A-Za-z_]*$/i.test(linePrefix)) {
                    return modules
                        .filter(name => startsWithPrefix(name, prefix))
                        .map(name => makeItem(
                            name,
                            vscode.CompletionItemKind.Module,
                            'ByteC module',
                            wordRange
                        ));
                }

                const items = [];

                // Built-in instructions, including stack operations.
                for (const name of instructions) {
                    if (startsWithPrefix(name, prefix)) {
                        let detail = 'ByteC instruction';

                        if (name === 'PUSH') {
                            detail = 'ByteC stack instruction — push a value onto the stack';
                        } else if (name === 'POP') {
                            detail = 'ByteC stack instruction — pop a value into a register';
                        } else if (name === 'STACK_SIZE') {
                            detail = 'ByteC stack instruction — write the current stack size into a register';
                        } else if (name === 'INT') {
                            detail = 'ByteC variable instruction — declare and initialize a numeric variable';
                        } else if (name === 'VAR_GET') {
                            detail = 'ByteC variable instruction — read a variable into a register';
                        } else if (name === 'VAR_PUT') {
                            detail = 'ByteC variable instruction — write an integer literal or register value into a variable';
                        }

                        items.push(makeItem(
                            name,
                            vscode.CompletionItemKind.Keyword,
                            detail,
                            wordRange
                        ));
                    }
                }

                // Audio instructions require MODULE audio in the main file.
                if (data.modules.has('audio')) {
                    for (const name of audioInstructions) {
                        if (startsWithPrefix(name, prefix)) {
                            items.push(makeItem(
                                name,
                                vscode.CompletionItemKind.Function,
                                'ByteC audio module instruction',
                                wordRange
                            ));
                        }
                    }
                }

                // FFI instructions require MODULE ffi in the main file.
                if (data.modules.has('ffi')) {
                    for (const name of ffiInstructions) {
                        if (startsWithPrefix(name, prefix)) {
                            items.push(makeItem(
                                name,
                                vscode.CompletionItemKind.Function,
                                'ByteC FFI module instruction',
                                wordRange
                            ));
                        }
                    }
                }

                // Registers.
                for (const name of registers) {
                    if (startsWithPrefix(name, prefix)) {
                        items.push(makeItem(
                            name,
                            vscode.CompletionItemKind.Variable,
                            'ByteC register',
                            wordRange
                        ));
                    }
                }

                return items;
            }
        },

        ...'abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_'.split('')
    );

    context.subscriptions.push(provider);
}

function deactivate() {}

module.exports = {
    activate,
    deactivate
};
