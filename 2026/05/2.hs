import Numeric (showOct)
import Data.List (nub, sort, elemIndex)

data Button =
        Append Integer |
        Mult Integer |
        Div Integer |
        Replace Char Char |
        Octal |
        Backspace |
        Error String
    deriving (Eq, Ord, Show)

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

buildCombinations :: [a] -> [[a]]
buildCombinations s = [[x] | x <- s] ++ [ x : y | y <- buildCombinations s, x <- s ]

replace a b []              = []
replace a b (x:xs) | a == x = b : replace a b xs
replace a b (x:xs)          = x : replace a b xs

limit n m | m <= 9999 = m
limit n m             = n

runButton n (Append  x  ) = (limit n ((n * 10) + x))
runButton n (Mult    x  ) = (limit n (n * x))
runButton n (Div     x  ) = (limit n (n `div` x))
runButton n (Replace a b) = (limit n (read (replace a b (show n))))
runButton n (Octal      ) = (limit n (read (showOct n "")))
runButton n (Backspace  ) = (limit n (n `div` 10))

--runCombination = foldl runButton 0

tryButton :: [Integer] -> Integer -> Button -> [Integer]
tryButton results n b =
    let result = runButton n b in
    if elemIndex result results /= Nothing then []
    else                                        [result]

tryButtons :: [Integer] -> [Button] -> Integer -> [Integer]
tryButtons results buttons n = nub (concat (tryButton results n <$> buttons))

runNewButtonPresses :: [Integer] -> [Button] -> [Integer] -> [Integer]
runNewButtonPresses results buttons numbers =
    case nub (concat(tryButtons results buttons <$> numbers)) of
        [] -> results
        newNumbers -> runNewButtonPresses (results ++ numbers) buttons newNumbers

main = do
    input <- readFile "input.txt"
    --let input = "[5] [*2] [1->4] [/3] [oct] [bksp]"
    --let input = "[9] [*9] [/2] [1->9] [oct] [bksp]"

    let buttons      = parseButtons input
    let numbers      = (nub . sort) (runNewButtonPresses [] buttons [0])

    putStrLn (show buttons)
    putStrLn (show numbers)
    putStrLn (show (sum numbers))
