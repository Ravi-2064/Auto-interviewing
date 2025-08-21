@echo off
echo Testing Limited Auto-Interviewing Application (5 Questions)
echo =========================================================
echo.
echo This will test the application with 5 questions and show the summary.
echo.
pause

echo Starting limited test...
echo.

REM Test with sample answers for 5 questions
(
echo A class is a blueprint that defines structure and behavior. An object is an instance of a class with actual data.
echo 1
echo Polymorphism allows objects of different classes to be treated as objects of a common superclass, enabling method overriding.
echo 1
echo Stack memory stores local variables and function calls with static allocation. Heap memory uses dynamic allocation for objects.
echo 1
echo Garbage collection automatically identifies and removes unreferenced objects to prevent memory leaks in Java.
echo 1
echo Dependency injection provides dependencies from outside rather than creating them internally, improving testability.
echo 1
) | .\Release\auto_interviewing_console.exe

echo.
echo Test completed! The application should have shown the detailed summary.
pause
