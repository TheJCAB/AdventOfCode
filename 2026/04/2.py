
# input = [
#     "rgbrgbrgbr",
#     "?rv",
#     "o??v???y",
#     "??bg?v??",
#     "??b?????",
#     "???",
# ]

# input = [
#     "o?",
# ]

lines = ""
with open("input.txt", "r", encoding="utf-8") as f:
    lines = [line.rstrip("\n") for line in f]

input = [ "".join(lines) ]

total = 0
for line in input:
    # print(line)
    histogram = {}
    for char in line:
        if char != '?':
            histogram[char] = histogram.get(char, 0) + 1
    # print(histogram)
    minLength = len(histogram)
    # If the barcode is all '?', then the solution is trivial.
    if minLength == 0:
        print(line, ' Solution: ?')
        total += 1
        continue
    for i in range(minLength, len(line) + 1):
        pattern = line[:i]
        # print("length: ", i)
        for j in range(i, len(line), i):
            segment = line[j:j+i]
            # print(j, " segment: ", segment, " pattern: ", pattern)
            for k in range(0, len(segment)):
                # print("k: ", k, " segment[k]: ", segment[k], " pattern[k]: ", pattern[k])
                if (pattern[k] == '?'):
                    pattern = pattern[:k] + segment[k] + pattern[k+1:]
                    continue
                if (pattern[k] == '?') or (segment[k] == '?'):
                    continue
                if (pattern[k] != segment[k]):
                    break
            else:
                continue
            break
        else:
            print(line, ' Solution: ', pattern)
            total += i
            break
    else:
        print('No solution found for line: ', line)


print("Total: ", total)
