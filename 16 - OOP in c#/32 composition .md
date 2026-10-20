**Composition** is a core Object-Oriented Programming (OOP) design technique where a complex class is built by **combining simpler objects** as its internal parts, rather than relying on class inheritance.

While **Inheritance** models an **"IS-A"** relationship (`Dog` *is an* `Animal`), **Composition** models a **"HAS-A"** relationship (`Car` *has an* `Engine`).

---

## 1. Real-World Analogy: Building a Car

Think of a physical car. A car is not created by inheriting from an engine, a transmission, and four wheels. Instead, a car is **composed** of these individual components working together.

```text
               ┌──────────┐
               │   Car    │
               └────┬─────┘
                    │
      ┌─────────────┼─────────────┐
      │             │             │
      ▼             ▼             ▼
┌───────────┐ ┌───────────┐ ┌───────────┐
│  Engine   │ │   Wheel   │ │Transmission│
└───────────┘ └───────────┘ └───────────┘

```

---

## 2. Code Example in C#

Here is how you express composition in C#: the `Car` class holds private instances of `Engine` and `Wheel` as its internal fields.

```csharp
// Component 1
public class Engine
{
    public void Start()
    {
        Console.WriteLine("Engine vroom!");
    }
}

// Component 2
public class Wheel
{
    public void Rotate()
    {
        Console.WriteLine("Wheels spinning...");
    }
}

// Composite Class (Uses Composition)
public class Car
{
    // Car "HAS-A" Engine and "HAS-A" Wheel
    private readonly Engine _engine = new Engine();
    private readonly Wheel _wheel = new Wheel();

    public void Drive()
    {
        _engine.Start();   // Delegates work to internal component
        _wheel.Rotate();   // Delegates work to internal component
        Console.WriteLine("Car is driving forward.");
    }
}

```

When `Car.Drive()` is called, it doesn't do the engine work itself—it **delegates** the task to its internal `Engine` object.

---

## 3. The OOP Golden Rule: "Favor Composition Over Inheritance"

A famous rule in software engineering states: **"Favor object composition over class inheritance."**

Here is why developers prefer composition over inheritance for complex systems:

### A. Avoids Class Explosion & Fragile Base Classes

With deep inheritance hierarchies, changing a single line in a base class can silently break dozens of child classes down the chain. Composition isolates behaviors into independent, self-contained classes.

### B. Allows Dynamic Behavior Changes at Runtime

Inheritance is **static (compile-time)**: once `Dog` inherits `Animal`, you cannot change its base class while the program is running.

Composition is **dynamic (runtime)**: because a class holds references to components via interfaces, you can swap those components out on the fly.

```csharp
public class ElectricEngine : IEngine { /* ... */ }
public class V8Engine : IEngine { /* ... */ }

public class Car
{
    private IEngine _engine;

    // You can swap the engine dynamically at any time!
    public void SwapEngine(IEngine newEngine)
    {
        _engine = newEngine;
    }
}

```

---

## Summary Comparison

| Metric | Inheritance | Composition |
| --- | --- | --- |
| **Relationship** | **"IS-A"** (`Dog` is an `Animal`) | **"HAS-A"** (`Car` has an `Engine`) |
| **Binding** | Static / Compile-Time | Dynamic / Runtime |
| **Coupling** | Tight (child depends heavily on parent internal details) | Loose (interacts via public interfaces/methods) |
| **Flexibility** | Rigid, hard to modify deep hierarchies | Highly flexible, easy to swap or extend individual parts |