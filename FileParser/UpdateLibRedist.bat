:: 1. Define the absolute Roots
set SOURCE_DIR=C:\Users\reidy\source\repos\AdventofCode2025\FileParser\FileParser
set DEST_ROOT=C:\Users\reidy\source\repos\AdventofCode2025\Common\FileParser

:: 2. Combine them to create the actual destinations
set FINAL_INCLUDE=%DEST_ROOT%\Include
set FINAL_DEBUG=%DEST_ROOT%\Debug
set FINAL_RELEASE=%DEST_ROOT%\Release

:: 3. Define the relative source of the compiled libs
:: Note: These are usually relative to the SOLUTION root, not the PROJECT root
set LIB_SOURCE=C:\Users\reidy\source\repos\AdventofCode2025\FileParser\x64

robocopy "%SOURCE_DIR%" "%FINAL_INCLUDE%" "*.h" /XO

robocopy "%LIB_SOURCE%\Debug" "%FINAL_DEBUG%" "*.lib" /XO

robocopy "%LIB_SOURCE%\Release" "%FINAL_RELEASE%" "*.lib" /XO