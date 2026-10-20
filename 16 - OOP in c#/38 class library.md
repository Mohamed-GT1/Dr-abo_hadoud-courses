A **Class Library** is a compiled project in .NET that contains reusable classes, interfaces, structures, and methods, but **does not have an entry point** (no `static void Main()` method).

Instead of running as a standalone application (an `.exe`), a class library compiles into a **`.dll` (Dynamic Link Library)** file. Its sole purpose is to be referenced and used by other projects.

---

## 1. Why Use a Class Library?

Class libraries solve three major architectural needs:

* **Code Reusability:** Write a piece of logic once (e.g., payment processing, password hashing, database access) and use it across multiple applications (e.g., a Web API, a Console app, and a Desktop app).
* **Modular Architecture:** Split a large system into smaller, manageable, and decoupled projects.
* **IP Protection / Distribution:** Package your business logic into a `.dll` to share with other developers or publish as a **NuGet package** without sharing your original `.cs` source code files.

---

## 2. Real-World Structure

Imagine building a university system with multiple front-end applications:

```text
               MySolution.sln
                     │
    ┌────────────────┼────────────────┐
    │                │                │
    ▼                ▼                ▼
WebPortal       AdminConsole     MobileApp
 (.csproj)        (.csproj)      (.csproj)
    │                │                │
    └────────────────┼────────────────┘
                     │  (All reference)
                     ▼
             UniversityCore.dll ◄── Class Library (.csproj)
             ├── Student.cs
             ├── Course.cs
             └── GradeCalculator.cs

```

Because `GradeCalculator` lives inside `UniversityCore.dll`, all three front-end applications share the exact same calculation logic. If the grading policy changes, you update it once in the Class Library, rebuild, and all apps immediately use the new logic.

---

## 3. Executable Project vs. Class Library Project

In your `.csproj` file, the difference between an executable application and a class library comes down to a single configuration tag:

| Feature | Executable Application (Console, Web API, WPF) | Class Library |
| --- | --- | --- |
| **Output Format** | `.exe` (or executable `.dll`) | `.dll` |
| **Has `Main()` entry point?** | **Yes** | **No** |
| **Can be run directly?** | **Yes** (Double-click or run via terminal) | **No** (Cannot be executed on its own) |
| **`.csproj` Target** | `<OutputType>Exe</OutputType>` | `<OutputType>Library</OutputType>` |

---

## 4. How to Use a Class Library in C#

1. **Create the Project:** Create a new project of type **Class Library** in Visual Studio or via terminal:
```bash
dotnet new classlib -n MySharedLibrary

```


2. **Build the Project:** Compiling it generates `MySharedLibrary.dll`.
3. **Reference It:** In your main application project, add a reference to the Class Library project or its compiled `.dll`.
4. **Use It in Code:**
```csharp
using MySharedLibrary; // Bring namespace into scope

class Program
{
    static void Main()
    {
        // Use class from the referenced .dll
        var calculator = new GradeCalculator();
        calculator.ProcessGrades();
    }
}

```