@echo off
echo Testing Auto-Interviewing Application with Enhanced Features
echo ===========================================================
echo.
echo This will test the application with sample answers to demonstrate:
echo - AI Verification (working in demo mode)
echo - Enhanced Feedback
echo - Scoring System
echo - Detailed Summary
echo - Category and Difficulty Analysis
echo.
pause

echo Starting application test...
echo.

REM Test with sample answers - simulating user input
(
echo 1
echo A class is a blueprint or template that defines the structure and behavior of objects. An object is an instance of a class that contains actual data and can perform actions.
echo 1
echo Polymorphism allows objects of different classes to be treated as objects of a common superclass. It enables method overriding and overloading, providing flexibility in code design.
echo 1
echo Stack memory is used for static allocation and stores local variables and function calls. Heap memory is used for dynamic allocation and stores objects created at runtime.
echo 1
echo Garbage collection automatically manages memory by identifying and removing objects that are no longer referenced, preventing memory leaks in Java applications.
echo 1
echo Dependency injection is a design pattern where dependencies are provided to a class from outside rather than created internally, improving testability and loose coupling.
echo 3
echo 5
) | .\Release\auto_interviewing_console.exe

echo.
echo Test completed! Check the output above to see all enhanced features working.
pause
