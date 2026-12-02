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

# --- Example Usage ---
cpp_code = """


vector<pt> seq;
pt translation;int n;
//int sgn(long long val) { return val > 0 ? 1 : (val == 0 ? 0 : -1); }
bool lexComp(const pt &l, const pt &r) {
    if (sign(l.x - r.x) != 0)
        return l.x < r.x;
    return l.y < r.y;
}

bool pointInTriangle(pt a, pt b, pt c, pt point) {
    T s1 = abs(cross3(a, b, c));
    T s2 = abs(cross3(point, a, b)) + abs(cross3(point, b, c)) + abs(cross3(point, c, a));
    return sign(s1 - s2) == 0;
}

void prepare(vector<pt> &points) {
    n = points.size();
    int pos = 0;
    for (int i = 1; i < n; i++) {
        if (lexComp(points[i], points[pos])) pos = i;
    }
    rotate(points.begin(), points.begin() + pos, points.end());

    n--;
    seq.resize(n);
    for (int i = 0; i < n; i++)
        seq[i] = points[i + 1] - points[0];
    translation = points[0];
}

bool pointInConvexPolygon(pt point) {
    point = point - translation;
    if (sign(cross(seq[0], point)) != 0 &&
            sign(cross(seq[0], point)) != sign(cross(seq[0], seq[n - 1])))
        return false;
    if (sign(cross(seq[n - 1], point)) != 0 &&
            sign(cross(seq[n - 1], point)) != sign(cross(seq[n - 1], seq[0])))
        return false;

    if (sign(cross(seq[0], point)) == 0)
        return NORM(seq[0]) >= NORM(point);

    int l = 0, r = n - 1;
    while (r - l > 1) {
        int mid = (l + r) / 2;
        int pos = mid;
        if (sign(cross(seq[pos], point)) >= 0)
            l = mid;
        else
            r = mid;
    }
    int pos = l;
    return pointInTriangle(seq[pos], seq[pos + 1], pt(0, 0), point);
}



"""

print(compact_and_format_cpp(cpp_code))