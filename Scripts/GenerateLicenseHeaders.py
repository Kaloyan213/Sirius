
import re
from datetime import datetime
from pathlib import Path

AUTHOR = "Kaloyan Badankov"
TARGET_EXTENSIONS = {".h", ".cpp"}


def ordinal(n):
    """Return a number with its ordinal suffix."""
    if 11 <= n % 100 <= 13:
        suffix = "th"
    else:
        suffix = {1: "st", 2: "nd", 3: "rd"}.get(n % 10, "th")

    return f"{n}{suffix}"


def format_date(date):
    """Format the date like Tuesday, September 8th 2026, 1:00:05 am."""
    time_string = date.strftime("%I:%M:%S %p")
    time_string = (
        time_string.lstrip("0")
        .replace("AM", "am")
        .replace("PM", "pm")
    )

    return (
        f"{date.strftime('%A, %B')} "
        f"{ordinal(date.day)} "
        f"{date.year}, "
        f"{time_string}"
    )


def get_file_path(filepath, project_root):
    """Generate a project-relative path."""
    try:
        relative_path = filepath.parent.resolve().relative_to(
            project_root.resolve()
        )
        relative_path = relative_path.as_posix()
    except ValueError:
        relative_path = filepath.parent.name

    parts = [project_root.name]

    if relative_path not in ("", "."):
        parts.append(relative_path)

    return "/" + "/".join(parts)


def get_header_field(header, field_name):
    """Extract a field from an existing licence header."""
    pattern = rf"^\s*\*\s*{re.escape(field_name)}:\s*(.*?)\s*$"
    match = re.search(pattern, header, re.MULTILINE)

    return match.group(1).strip() if match else None


def extract_existing_header(content):
    """Find an existing copyright header at the beginning of a file."""
    stripped_content = content.lstrip()
    leading_whitespace = len(content) - len(stripped_content)

    if not stripped_content.startswith("/*"):
        return None, content

    header_end = stripped_content.find("*/")

    if header_end == -1:
        return None, content

    header = stripped_content[:header_end + 2]

    if "Copyright (c)" not in header or AUTHOR not in header:
        return None, content

    remaining_content = content[
        leading_whitespace + header_end + 2:
    ].lstrip("\r\n")

    return header, remaining_content


def prompt_for_brief(filepath, display_path):
    """Prompt for a non-empty brief describing a header file."""
    print(f"\nBrief required for: {filepath.name}")
    print(f"Path: {display_path}")

    while True:
        brief = input("Enter a brief description: ").strip()

        if brief:
            return " ".join(brief.split())

        print("The brief cannot be empty. Please enter a description.")


def create_header(filepath, project_root, brief=None, existing_header=None):
    """Generate the complete licence header."""
    now = datetime.now()

    created_date = (
        get_header_field(existing_header, "Created Date")
        if existing_header else None
    )

    existing_year = None

    if existing_header:
        year_match = re.search(
            r"Copyright \(c\)\s*(\d{4})",
            existing_header
        )

        if year_match:
            existing_year = year_match.group(1)

    created_date = created_date or format_date(now)
    copyright_year = existing_year or str(now.year)

    display_path = get_file_path(filepath, project_root)

    header_lines = [
        "/*",
        f" * Filename: {filepath.name}",
        f" * Path: {display_path}",
        f" * Created Date: {created_date}",
        f" * Author: {AUTHOR}",
    ]

    # Only header files (.h) require a Brief.
    if filepath.suffix.lower() == ".h" and brief:
        header_lines.append(f" * Brief: {brief}")

    header_lines.extend([
        " *",
        f" * Copyright (c) {copyright_year} {AUTHOR}",
        " */"
    ])

    return "\n".join(header_lines)


def add_copyright_to_files(directory, project_root):
    """Add or update copyright headers in target files."""
    directory = Path(directory)

    if not directory.exists():
        print(f"Directory does not exist: {directory}")
        return

    for filepath in sorted(directory.rglob("*")):
        if not filepath.is_file():
            continue

        if filepath.suffix.lower() not in TARGET_EXTENSIONS:
            continue

        try:
            content = filepath.read_text(encoding="utf-8")

            existing_header, remaining_content = extract_existing_header(
                content
            )

            display_path = get_file_path(filepath, project_root)

            brief = None

            # Only .h files need a description.
            if filepath.suffix.lower() == ".h":
                brief = (
                    get_header_field(existing_header, "Brief")
                    if existing_header else None
                )

                if not brief:
                    brief = prompt_for_brief(filepath, display_path)

            new_header = create_header(
                filepath,
                project_root,
                brief,
                existing_header
            )

            new_content = f"{new_header}\n\n{remaining_content}"

            if new_content != content:
                filepath.write_text(new_content, encoding="utf-8")
                print(f"Updated: {filepath}")

        except UnicodeDecodeError:
            print(f"Skipped (not valid UTF-8): {filepath}")

        except Exception as error:
            print(f"Error processing {filepath}: {error}")


if __name__ == "__main__":
    SCRIPT_DIR = Path(__file__).resolve().parent
    PROJECT_ROOT = SCRIPT_DIR.parent / "SiriusEngine"

    INCLUDE_DIR = PROJECT_ROOT / "include"
    SOURCE_DIR = PROJECT_ROOT / "source"

    if not PROJECT_ROOT.is_dir():
        raise FileNotFoundError(
            f"Project directory not found: {PROJECT_ROOT}"
        )

    add_copyright_to_files(INCLUDE_DIR, PROJECT_ROOT)
    add_copyright_to_files(SOURCE_DIR, PROJECT_ROOT)

    print("\nCopyright header update complete.")
