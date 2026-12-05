
--map = {
-- "#####",
-- "#####",
-- "#####",
-- "#####",
-- "#####"
--}
map = {}

for line in io.lines("input.txt") do
    table.insert(map, line)
end

count = 0

for i, line in ipairs(map) do
    max = #map - i -- Maximum size of the squares
    for j = 1, #line do
        for k = 1, max do
            if line:sub(j, j) == '#' and line:sub(j + k, j + k) == '#' and map[i + k] and map[i + k]:sub(j, j) == '#' and map[i + k]:sub(j + k, j + k) == '#' then
                -- Found square of size k starting at (i, j)
                count = count + 1
            end
        end
    end
end

print("Count: " .. count)
