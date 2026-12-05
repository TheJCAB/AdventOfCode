
--map = {
-- "#.###",
-- ".##.#",
-- "##.##",
-- ".#.#.",
-- ".##.#"
--}
--map = {
-- "..#....",
-- "....#..",
-- ".#....#",
-- "...#...",
-- "#....#.",
-- "..#....",
-- "....#.."
--}
--map = {
-- "#######",
-- "#######",
-- "#######",
-- "#######",
-- "#######",
-- "#######",
-- "#######"
--}
map = {}

for line in io.lines("input.txt") do
    table.insert(map, line)
end

count = 0

for i = 1, #map - 1 do
    line = map[i]
    max_i = #map - i -- Maximum size of the squares vertically
    for j = 1, #line - 1 do
        max_j = #line - j -- Maximum size of the squares horizontally
        if line:sub(j, j) == '#' then
            for a = 1, math.min(max_i, max_j) do
                for b = 0, math.min(max_i - a, j - 1) do
                    --print("Checking square at (" .. j .. ", " .. i .. ") with size " .. a .. ", " .. b .. " max " .. max_i .. ", " .. max_j)
                    --if j + a - b > 0 and a + b <= max_i then
                        if map[i + b]:sub(j + a, j + a) == '#' and map[i + a]:sub(j - b, j - b) == '#' and map[i + a + b]:sub(j + a - b, j + a - b) == '#' then
                        -- Found square of size a starting at (i, j)
                        --print("Found square at (" .. j .. ", " .. i .. ") with size " .. a .. ", " .. b)
                        count = count + 1
                        end
                    --end
                end
            end
        end
    end
end

print("Count: " .. count)
