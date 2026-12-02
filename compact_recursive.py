import os
from pathlib import Path

def compact_and_format_cpp(source_code: str) -> str:
    # 1. Sanitize text: Convert Non-Breaking Spaces (NBSP) to regular spaces
    source_code = source_code.replace('\xa0', ' ')
    lines = [line.expandtabs(4) for line in source_code.splitlines()]

    # 2. Detect the base indentation step safely
    base_step = 4
    for line in lines:
        stripped = line.lstrip()
        # Ignore empty lines, preprocessor directives, and comments to find true code indent
        if not stripped or stripped.startswith(("#", "//", "/*", "*")):
            continue
        leading_spaces = len(line) - len(stripped)
        if leading_spaces > 0:
            base_step = leading_spaces
            break

    transformed_lines = []
    in_comment_block = False

    # 3. Process comments and strictly calculate mathematical indentation
    for line in lines:
        stripped = line.lstrip()
        if not stripped and not in_comment_block:
            transformed_lines.append("")
            continue

        current_indent = len(line) - len(stripped)
        num_levels = current_indent // base_step
        extra_spaces = current_indent % base_step
        
        # Lock block levels to exactly 4 spaces, but preserve minor alignment offsets (+1 space for ' *')
        new_indent = " " * ((num_levels * 4) + extra_spaces)

        if not in_comment_block:
            if stripped.startswith("/**") or stripped.startswith("/*"):
                in_comment_block = True
                opener_len = 3 if stripped.startswith("/**") else 2
                remainder = stripped[opener_len:]
                new_stripped = "//" + remainder
                
                if "*/" in remainder:
                    in_comment_block = False
                    new_stripped = new_stripped.replace("*/", "//")
                    
                transformed_lines.append(new_indent + new_stripped)
            else:
                transformed_lines.append(new_indent + stripped)
        else:
            if "*/" in stripped:
                in_comment_block = False
                new_stripped = stripped.replace("*/", "//")
                transformed_lines.append(new_indent + new_stripped)
            else:
                if stripped.startswith("*"):
                    new_stripped = "//" + stripped[1:]
                    transformed_lines.append(new_indent + new_stripped)
                else:
                    transformed_lines.append(new_indent + stripped)

    # 4. Apply compaction rules (empty line deletion & bracket pulling)
    compacted_lines = []
    for line in transformed_lines:
        stripped_line = line.strip()
        
        if not stripped_line:
            continue
            
        if len(stripped_line) == 1 and stripped_line in "{}[]()":
            if compacted_lines:
                compacted_lines[-1] += stripped_line
            else:
                compacted_lines.append(line)
        else:
            compacted_lines.append(line)

    return '\n'.join(compacted_lines)


def process_directory(target_dir: str = "."):
    """Recursively finds and compacts all .cpp files in the target directory."""
    base_path = Path(target_dir)
    
    # rglob searches recursively through all directories for the given pattern
    cpp_files = list(base_path.rglob("*.cpp"))
    
    if not cpp_files:
        print(f"No .cpp files found in '{base_path.resolve()}' or its subdirectories.")
        return

    print(f"Found {len(cpp_files)} .cpp file(s). Starting compaction...\n")
    
    success_count = 0
    for file_path in cpp_files:
        try:
            # Read the original file
            with open(file_path, 'r', encoding='utf-8') as f:
                source_code = f.read()
            
            # Apply the formatting logic
            compacted_code = compact_and_format_cpp(source_code)
            
            # Overwrite the file with the new code
            with open(file_path, 'w', encoding='utf-8') as f:
                f.write(compacted_code)
                
            print(f"[\u2713] Compacted: {file_path}")
            success_count += 1
            
        except Exception as e:
            print(f"[X] Error processing {file_path}: {e}")

    print(f"\nDone! Successfully compacted {success_count} out of {len(cpp_files)} files.")

if __name__ == "__main__":
    # You can change "." to any specific directory path if you want to target a specific folder
    process_directory(".")