ADO.NET architecture is built around a clean separation between **data access** (communicating with a specific database) and **data manipulation** (working with data in memory). It supports two distinct operational models: a **connected model** for fast, direct database access and a **disconnected model** for caching and manipulating data offline.

At a high level, the architecture is split into two primary halves:

1. **.NET Data Providers:** Database-specific components that establish a connection, run commands, and stream results.
2. **The `DataSet` (Disconnected Layer):** Database-agnostic in-memory structures that store tables, rows, columns, and relationships independent of any database source.

---

### 1. .NET Data Providers (The Connected Layer)

A Data Provider is the bridge between your C# application and a specific database engine (e.g., `Microsoft.Data.SqlClient` for SQL Server, `Npgsql` for PostgreSQL). Every provider implements a standard set of four core objects:

* **`Connection` (e.g., `SqlConnection`):** Manages the physical network session to the database using a connection string. It handles opening/closing the session, connection pooling, and starting database transactions (`BeginTransaction()`).
* **`Command` (e.g., `SqlCommand`):** Encapsulates a SQL statement (`SELECT`, `INSERT`, `UPDATE`, `DELETE`) or a stored procedure name. It holds SQL parameters (`SqlParameter`) to prevent SQL injection and executes queries via three main methods:
* `ExecuteReader()`: Returns a stream of rows.
* `ExecuteNonQuery()`: Executes commands that modify data and returns the count of affected rows.
* `ExecuteScalar()`: Returns a single value (first column of the first row), ideal for aggregates like `COUNT(*)`.


* **`DataReader` (e.g., `SqlDataReader`):** Provides a **connected, forward-only, read-only** stream of rows directly from the database. Because it reads one row at a time into memory over an open connection, it is the fastest, lowest-overhead way to read data in .NET.
* **`DataAdapter` (e.g., `SqlDataAdapter`):** Acts as the bridge between the connected database and the disconnected `DataSet`. It bundles four internal `Command` objects (`SelectCommand`, `InsertCommand`, `UpdateCommand`, `DeleteCommand`). Calling `.Fill()` opens a connection, fetches rows into a `DataTable`/`DataSet`, and immediately closes the connection. Calling `.Update()` pushes local changes back to the database.

---

### 2. The `DataSet` (The Disconnected Layer)

The `DataSet` resides in the `System.Data` namespace and has zero knowledge of where its data came from (SQL Server, XML, or manually constructed in code). It acts as an **in-memory relational cache**:

* **`DataSet`:** The top-level container holding a collection of `DataTable` objects (`Tables`) and `DataRelation` objects (`Relations`). It can serialize its entire state and schema directly to and from XML.
* **`DataTable`:** Represents a single in-memory table of relational data.
* **`DataColumn`:** Defines the schema of the table (column names, .NET data types, nullability, auto-increment rules, and default values).
* **`DataRow`:** Represents an actual record in the table. Each `DataRow` tracks its own `RowState` (`Unchanged`, `Added`, `Modified`, `Deleted`) and maintains both `Original` and `Current` versions of its values so the `DataAdapter` knows what SQL statements to generate on update.
* **`Constraint`:** Enforces local data integrity inside memory, including `UniqueConstraint` (primary/unique keys) and `ForeignKeyConstraint` (cascading updates/deletes).


* **`DataRelation`:** Links two `DataTable` objects together via parent-child key columns, enabling hierarchical navigation between related rows in memory without re-querying the database.
* **`DataView`:** Provides a customizable, bindable view of a `DataTable` for sorting, filtering (`RowFilter`), and searching—commonly bound directly to UI controls like a WinForms `DataGridView`.

---

### Connected vs. Disconnected Workflow

| Feature | Connected Model (`DataReader`) | Disconnected Model (`DataSet` + `DataAdapter`) |
| --- | --- | --- |
| **Connection State** | Stays open for the entire duration of reading rows. | Opens briefly to fetch/save data, then closes immediately. |
| **Memory Footprint** | Minimal (holds only one row in buffer at a time). | High (loads the entire result set into RAM). |
| **Navigation & Editing** | Forward-only, read-only. | Random access (forward/backward), full in-memory CRUD, sorting, and filtering. |
| **Primary Use Case** | High-throughput web APIs, backend services, mapping directly to C# domain models/DTOs. | Desktop apps (WinForms/WPF), caching lookup tables, multi-table offline batch edits. |

### How Modern .NET Uses This Architecture

In modern ASP.NET Core and backend development, you almost exclusively use the **Connected Provider components** (`DbConnection`, `DbCommand`, and `DbDataReader`)—either directly or underneath **Dapper** and **Entity Framework Core**—to map streamed rows straight into strongly-typed C# classes rather than using heavy `DataSet` objects.