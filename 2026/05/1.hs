import Numeric (showOct)
import Data.List (nub, sort)

data Button =
        Append Integer |
        Mult Integer |
        Div Integer |
        Replace Char Char |
        Octal |
        Backspace |
        Error String
    deriving Show

isDigit c = c >= '0' && c <= '9'

charToInteger d | isDigit d = toInteger (fromEnum d - fromEnum '0')

parseButtons ""                                                = []
parseButtons (' ':xs)                                          = parseButtons xs
parseButtons ('\n':xs)                                         = parseButtons xs
parseButtons ('[':d:']':xs)           | isDigit d              = Append  (charToInteger d) : parseButtons xs
parseButtons ('[':'*':d:']':xs)       | isDigit d              = Mult    (charToInteger d) : parseButtons xs
parseButtons ('[':'/':d:']':xs)       | isDigit d              = Div     (charToInteger d) : parseButtons xs
parseButtons ('[':a:'-':'>':b:']':xs) | isDigit a && isDigit b = Replace a b               : parseButtons xs
parseButtons ('[':'o':'c':'t':']':xs)                          = Octal                     : parseButtons xs
parseButtons ('[':'b':'k':'s':'p':']':xs)                      = Backspace                 : parseButtons xs
parseButtons xs                                                = [ Error xs ]

buildCombinations :: Integer -> [Button] -> [[Button]]
buildCombinations 0 _  = [[]]
buildCombinations n xs = [ x : y | x <- xs, y <- buildCombinations (n - 1) xs ]

replace a b []              = []
replace a b (x:xs) | a == x = b : replace a b xs
replace a b (x:xs)          = x : replace a b xs

runCombination n []                 = n
runCombination n (Append  x   : xs) = runCombination ((n * 10) + x)                xs
runCombination n (Mult    x   : xs) = runCombination (n * x)                       xs
runCombination n (Div     x   : xs) = runCombination (n `div` x)                   xs
runCombination n (Replace a b : xs) = runCombination (read (replace a b (show n))) xs
runCombination n (Octal       : xs) = runCombination (read (showOct n ""))         xs
runCombination n (Backspace   : xs) = runCombination (n `div` 10)                  xs

main = do
    input <- readFile "input.txt"
    --let input = "[5] [*2] [1->4] [/3] [oct] [bksp]"
    --let input = "[9] [*9] [/2] [1->9] [oct] [bksp]"

    let buttons      = parseButtons input
    let combinations = buildCombinations 3 buttons
    let numbers      = (nub . sort) [ runCombination 0 x | x <- combinations ]

    -- putStrLn (show (runCombination 0 buttons))
    putStrLn (show buttons)
    -- putStrLn (show combinations)
    putStrLn (show numbers)
    putStrLn (show (sum numbers))
