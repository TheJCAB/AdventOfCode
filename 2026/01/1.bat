@echo off
setlocal enabledelayedexpansion

if not exist input.txt (
    echo input.txt not found.
    exit /b 1
)

rem Get the input histogram as environment variables.
for /F %%i in (input.txt) do (
    set /A aoc_01_1_id_%%i=!aoc_01_1_id_%%i!+1
)

rem We'll obtain 3 results.
for %%n in (1 2 3) do (

    rem Dump the list of IDs and their counts to a temporary file.
    set | findstr aoc_01_1_id_ > "%TEMP%\aoc_01_1_id_list.txt"

    rem We want to find the ID with the highest count.
    rem We'll track the highest count seen so far, starting past the minimum possible count.
    set aoc_01_1_HighestCount=0

    rem Loop through the list of IDs and their counts.
    rem Each entry looks like "aoc_01_1_id_###=###", where the two numbers are the ID and its count.
    rem Using '_' and '=' as token separators, and starting with 1, these are tokens 5 and 6.
    for /F "delims=_= tokens=5,6" %%i in (%TEMP%\aoc_01_1_id_list.txt) do (
        rem If we find a count that's higher than what's previously seen, record it as the new highest.
        if %%j gtr !aoc_01_1_HighestCount! (
            set aoc_01_1_HighestCount=%%j
            set aoc_01_1_HighestId=%%i
        )
    )

    rem At this point, we have found the ID with the highest count.
    rem Before we loop to find the next highest, we remove this ID from consideration.
    set aoc_01_1_id_!aoc_01_1_HighestId!=

    rem Record the ID of this highest count we just found.
    set aoc_01_1_HighestId_%%n=!aoc_01_1_HighestId!
)

rem The answer requested is the product of the three highest IDs.
set /A Answer=!aoc_01_1_HighestId_1! * !aoc_01_1_HighestId_2! * !aoc_01_1_HighestId_3!

rem Display the results.
echo.
echo Highest Ids: !aoc_01_1_HighestId_1! !aoc_01_1_HighestId_2! !aoc_01_1_HighestId_3!
echo Answer: %Answer%

rem Be neat: Clean up the temporary file used for storing ID counts.
del "%TEMP%\aoc_01_1_id_list.txt"
