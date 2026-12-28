#!/usr/bin/env python3
"""Maintain only matrix.runner in cross-platform.yml from official runner announcements."""

import json
import os
import re
import sys
from datetime import datetime, timedelta, timezone
from urllib.error import HTTPError, URLError
from urllib.request import Request, urlopen

ANNOUNCEMENTS = (
    "https://api.github.com/repos/actions/runner-images/issues"
    "?state=all&labels=Announcement&per_page=100&sort=created&direction=desc"
)
WORKFLOW = ".github/workflows/cross-platform.yml"

CHECKLIST = {
    "ubuntu slim": {"ubuntu-slim"},
    "ubuntu 22.04": {"ubuntu-22.04"},
    "ubuntu 22.04 arm64": {"ubuntu-22.04-arm"},
    "ubuntu 24.04": {"ubuntu-24.04"},
    "ubuntu 24.04 arm64": {"ubuntu-24.04-arm"},
    "ubuntu 26.04": {"ubuntu-26.04"},
    "ubuntu 26.04 arm64": {"ubuntu-26.04-arm"},
    "windows server 2022": {"windows-2022"},
    "windows server 2025": {"windows-2025"},
    "windows server 2025 with visual studio 2026": {"windows-2025-vs2026"},
    "windows desktop 11": {"windows-11-arm"},
    "windows desktop 11 with visual studio 2026": {"windows-11-vs2026-arm"},
    "macos 15": {"macos-15-intel"},
    "macos 15 arm64": {"macos-15"},
    "macos 26": {"macos-26-intel"},
    "macos 26 arm64": {"macos-26"},
    "xcode 27 arm64": {"xcode-27"},
}

LABEL_RE = re.compile(
    r"(?<![A-Za-z0-9_-])"
    r"(ubuntu-(?:slim|\d{2}\.\d{2}(?:-arm)?)|"
    r"windows-(?:latest|20\d{2}(?:-vs\d{4})?|11-arm|11-vs\d{4}-arm)|"
    r"macos-(?:latest|\d{2}(?:-intel)?)|xcode-\d+)"
    r"(?![A-Za-z0-9_-])",
    re.IGNORECASE,
)
MONTHS = (
    "January|February|March|April|May|June|July|August|September|October|"
    "November|December|Jan|Feb|Mar|Apr|Jun|Jul|Aug|Sep|Oct|Nov|Dec"
)
DATE_RE = re.compile(
    rf"({MONTHS}\s+\d{{1,2}}(?:st|nd|rd|th)?,\s+\d{{4}}|\d{{4}}-\d{{2}}-\d{{2}})",
    re.IGNORECASE,
)


def api_get(url, token):
    headers = {
        "Accept": "application/vnd.github+json",
        "X-GitHub-Api-Version": "2022-11-28",
        "User-Agent": "ByteC-Runner-Manager",
    }
    if token:
        headers["Authorization"] = f"Bearer {token}"
    try:
        with urlopen(Request(url, headers=headers), timeout=30) as response:
            return json.loads(response.read().decode("utf-8")), {
                key.lower(): value for key, value in response.headers.items()
            }
    except (HTTPError, URLError, TimeoutError, json.JSONDecodeError) as error:
        raise RuntimeError(f"GitHub API request failed: {error}") from error


def get_available_labels(token):
    """Return only runner labels listed in the official deployed-images table."""
    url = "https://raw.githubusercontent.com/actions/runner-images/main/README.md"
    headers = {"User-Agent": "ByteC-Runner-Manager"}
    if token:
        headers["Authorization"] = f"Bearer {token}"
    try:
        with urlopen(Request(url, headers=headers), timeout=30) as response:
            readme = response.read().decode("utf-8")
    except (HTTPError, URLError, TimeoutError, UnicodeDecodeError) as error:
        raise RuntimeError(f"Could not fetch official runner image list: {error}") from error

    section = re.search(
        r"^## Available Images\\s*$([\\s\\S]*?)^### Label scheme\\s*$",
        readme,
        re.IGNORECASE | re.MULTILINE,
    )
    if not section:
        raise RuntimeError("Could not locate Available Images in official runner-images README")

    labels = set(re.findall(r"`([A-Za-z0-9_.-]+)`", section.group(1)))
    if not labels:
        raise RuntimeError("Official Available Images table contained no runner labels")
    return labels


def get_announcements(token):
    issues, url, pages = [], ANNOUNCEMENTS, 0
    while url and pages < 10:
        payload, headers = api_get(url, token)
        if not isinstance(payload, list):
            raise RuntimeError("Unexpected runner-images announcements response")
        issues.extend(x for x in payload if isinstance(x, dict) and "pull_request" not in x)
        next_url = None
        for part in headers.get("link", "").split(","):
            if 'rel="next"' in part:
                match = re.search(r"<([^>]+)>", part)
                if match:
                    next_url = match.group(1)
        url, pages = next_url, pages + 1
    return issues


def parse_date(value):
    value = value.strip().rstrip(".,;")
    value = re.sub(r"(\d)(st|nd|rd|th)\b", r"\1", value, flags=re.IGNORECASE)
    for fmt in ("%B %d, %Y", "%b %d, %Y", "%Y-%m-%d"):
        try:
            return datetime.strptime(value, fmt).date()
        except ValueError:
            pass
    return None


def find_retirement_date(title, body):
    if not re.search(r"\b(runner|image)\b", title, re.IGNORECASE):
        return None
    if not re.search(
        r"\b(will be removed|will be retired|removal date|retirement date|end of support|end of life|fully unsupported by)\b",
        title,
        re.IGNORECASE,
    ):
        return None

    # Use the date after the final-retirement wording, not an earlier
    # deprecation-start date that may also appear in the title.
    for marker in re.finditer(
        r"\b(will be removed|will be retired|removal date|retirement date|end of support|end of life|fully unsupported by)\b",
        title,
        re.IGNORECASE,
    ):
        match = DATE_RE.search(title[marker.end():])
        if match:
            parsed = parse_date(match.group(1))
            if parsed:
                return parsed

    # Prefer the date stated after the retirement/removal wording. This avoids
    # accidentally using an earlier deprecation-start or brownout date.
    for line in body.splitlines():
        marker = re.search(r"\b(retirement|retired|removal|fully unsupported|end of support|end of life)\b", line, re.IGNORECASE)
        if marker:
            date_match = DATE_RE.search(line[marker.end():])
            if date_match:
                parsed = parse_date(date_match.group(1))
                if parsed:
                    return parsed

    section = re.search(
        r"(?:Target date|Removal date|Retirement date|End of support|End of life)"
        r"\s*:?\s*(.{0,300})",
        body,
        re.IGNORECASE | re.DOTALL,
    )
    if section:
        match = DATE_RE.search(section.group(1))
        if match:
            return parse_date(match.group(1))
    return None


def checklist_to_labels(name):
    if name in CHECKLIST:
        return CHECKLIST[name]

    match = re.fullmatch(r"ubuntu (\d{2}\.\d{2})( arm64)?", name)
    if match:
        suffix = "-arm" if match.group(2) else ""
        return {f"ubuntu-{match.group(1)}{suffix}"}

    match = re.fullmatch(r"macos (\d{2})( arm64)?", name)
    if match:
        suffix = "" if match.group(2) else "-intel"
        return {f"macos-{match.group(1)}{suffix}"}

    match = re.fullmatch(r"windows server (20\d{2})(?: with visual studio (20\d{2}))?", name)
    if match:
        suffix = f"-vs{match.group(2)}" if match.group(2) else ""
        return {f"windows-{match.group(1)}{suffix}"}

    match = re.fullmatch(r"windows desktop 11(?: with visual studio (20\d{2}))?", name)
    if match:
        suffix = f"-vs{match.group(1)}" if match.group(1) else ""
        return {f"windows-11{suffix}-arm"}

    match = re.fullmatch(r"xcode (\d+) arm64", name)
    if match:
        return {f"xcode-{match.group(1)}"}

    return set()


def affected_labels(body):
    labels, in_section = set(), False
    for line in body.splitlines():
        heading = re.match(r"^\s*#{1,6}\s+(.+)", line)
        if heading:
            text = heading.group(1).strip().lower()
            if "runner images affected" in text:
                in_section = True
                continue
            if in_section:
                break
        if not in_section:
            continue
        item = re.match(r"^\s*[-*]\s*\[[xX]\]\s*(.+?)\s*$", line)
        if item:
            name = item.group(1).replace(chr(96), "").strip().lower()
            name = re.sub(r"\s+", " ", name)
            labels.update(checklist_to_labels(name))
    return labels


def announced_new_labels(title, body):
    text = f"{title}\n{body}".lower()
    if not re.search(r"\b(ubuntu|windows|macos|xcode)\b", title, re.IGNORECASE):
        return set()
    if not re.search(
        r"generally available|now available|is now available|became available|"
        r"available for production|general availability",
        text,
    ):
        return set()
    if re.search(r"\b(preview|beta|alpha)\b", title, re.IGNORECASE):
        return set()

    candidates = [title]
    candidates.extend(
        line for line in body.splitlines()
        if re.search(r"\b(runner labels?|image labels?|runs-on)\b", line, re.IGNORECASE)
    )
    result = set()
    for candidate in candidates:
        for match in LABEL_RE.finditer(candidate):
            result.add(match.group(1).lower())
    return result


def matrix_range(lines):
    start = next(
        (i for i, line in enumerate(lines)
         if line.rstrip("\r\n") == "        runner:"),
        None,
    )
    if start is None:
        raise RuntimeError("Could not find matrix.runner in cross-platform.yml")
    end = next(
        (i for i in range(start + 1, len(lines)) if lines[i].startswith("    steps:")),
        None,
    )
    if end is None:
        raise RuntimeError("Could not find the end of matrix.runner")
    return start + 1, end


def labels_in_range(lines, start, end):
    result = set()
    for line in lines[start:end]:
        match = re.match(r"^          - ([A-Za-z0-9_.-]+)\s*(?:#.*)?$", line.rstrip("\r\n"))
        if match:
            result.add(match.group(1))
    return result


def update_matrix(content, remove, add):
    lines = content.splitlines(keepends=True)
    start, end = matrix_range(lines)
    current = labels_in_range(lines, start, end)
    removed = current & remove
    added = add - current - removed
    if not removed and not added:
        return content, set(), set()

    kept = []
    for line in lines[start:end]:
        match = re.match(r"^          - ([A-Za-z0-9_.-]+)\s*(?:#.*)?\r?\n?$", line)
        if match and match.group(1) in removed:
            continue
        kept.append(line)

    if added:
        newline = "\r\n" if any(line.endswith("\r\n") for line in lines) else "\n"
        kept.extend(f"          - {label}{newline}" for label in sorted(added))

    updated = "".join(lines[:start] + kept + lines[end:])
    check_lines = updated.splitlines(keepends=True)
    check_start, check_end = matrix_range(check_lines)
    final_labels = labels_in_range(check_lines, check_start, check_end)
    if final_labels != (current - removed) | added:
        raise RuntimeError("Runner matrix verification failed; refusing to write")
    return updated, removed, added


def main():
    token = os.environ.get("GITHUB_TOKEN") or os.environ.get("GH_TOKEN")
    path = os.path.join(os.environ.get("GITHUB_WORKSPACE", "."), WORKFLOW)
    if not os.path.isfile(path):
        raise RuntimeError(f"Workflow file not found: {path}")

    with open(path, "r", encoding="utf-8", newline="") as stream:
        original = stream.read()

    today = datetime.now(timezone.utc).date()
    announcements = get_announcements(token)
    available = get_available_labels(token)
    lines = original.splitlines(keepends=True)
    start, end = matrix_range(lines)
    current = labels_in_range(lines, start, end)

    remove, add, sources = set(), set(), []
    # Reconcile the matrix against the current official deployed-image list.
    # Historical announcements alone must never resurrect retired labels.
    remove.update(current - available)

    for issue in announcements:
        title = str(issue.get("title", ""))
        body = str(issue.get("body") or "")
        target = find_retirement_date(title, body)

        if target and today >= target - timedelta(days=1):
            affected = affected_labels(body)
            if affected:
                remove.update(affected)
                sources.append(f"{target.isoformat()}: {issue.get('html_url', '')}")

        add.update(announced_new_labels(title, body) & available)

    updated, removed, added = update_matrix(original, remove, add)
    print(f"Official announcements scanned: {len(announcements)}")
    print(f"Labels removed: {', '.join(sorted(removed)) or 'none'}")
    print(f"Labels added: {', '.join(sorted(added)) or 'none'}")
    for source in sorted(set(sources)):
        print(f"Retirement source: {source}")

    if updated == original:
        print("No runner matrix changes are required.")
        return 0

    with open(path, "w", encoding="utf-8", newline="") as stream:
        stream.write(updated)
    print(f"Updated only matrix.runner in {WORKFLOW}.")
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except Exception as error:
        print(f"runner_manager: {error}", file=sys.stderr)
        raise SystemExit(1)
