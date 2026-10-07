
## 1. Entities & Basic Attributes

### Regular Entities

* Each entity box becomes a **Table**.
* Primary attributes become **Columns**.
* The underlined attribute becomes the **Primary Key ($\text{PK}$)**.

### Composite Attributes

* Do **NOT** create a column for the parent attribute.
* Flatten the component attributes into individual columns.
* *Example:* `name (first_name, last_name)` $\rightarrow$ `first_name`, `last_name`.



### Multivalued Attributes (Double Oval)

* Extract the attribute into a **new child table**.
* Include a Foreign Key ($\text{FK}$) pointing back to the parent entity table.
* **Columns:** `[child_table_id (PK), parent_id (FK), attribute_value]`.

---

## 2. Mapping Relationships

### $1:1$ Relationship (One-to-One)

* **Rule:** Place the Foreign Key ($\text{FK}$) in the table of the mandatory side (or either side if both are mandatory/optional).
* **Constraints:** The $\text{FK}$ **MUST** be marked as **`UNIQUE`** and **`NOT NULL`** (if mandatory) to enforce $1:1$.

### $1:N$ Relationship (One-to-Many)

* **Rule:** Place the Primary Key of the "1" side into the "Many" ($N$) side table as a Foreign Key ($\text{FK}$).
* **Constraints:**
* Mandatory parent ($1..N$): $\text{FK}$ is **`NOT NULL`**.
* Optional parent ($0..N$): $\text{FK}$ can be **`NULL`**.


* *Note:* Do **NOT** place a `UNIQUE` constraint on a $1:N$ Foreign Key.

### $M:N$ Relationship (Many-to-Many)

* **Rule:** Create a separate **Bridge / Junction Table**.
* **Columns:**
* Dedicated Primary Key (e.g., `enrollment_id` $\text{PK}$).
* Foreign Key $\text{FK}_1$ pointing to Entity A.
* Foreign Key $\text{FK}_2$ pointing to Entity B.
* Any relationship attributes (e.g., `grade`, `enroll_date`).


* **Constraints:** Add a composite unique constraint `UNIQUE (entity_a_id, entity_b_id)` to prevent duplicate active relationships.

---

## 3. Advanced Concepts & Inheritance

### Generalization / Specialization (Subtypes & Supertypes)

#### Preferred Industry Pattern: Separate PK + FK (Table-Per-Type / TPT)

* Create a table for the **Supertype** (`PERSON`) containing shared attributes.
* Create a table for each **Subtype** (`STUDENT`, `INSTRUCTOR`).
* **Subtype Table Layout:**
* Dedicated Primary Key (`student_id` $\text{PK}$).
* Supertype Foreign Key (`person_id` $\text{FK}$) marked **`NOT NULL`** + **`UNIQUE`**.
* Unique subtype attributes (`gpa`).



#### Alternative Pattern: Single Table (Table-Per-Hierarchy / TPH)

* Create **one single table** containing all attributes of the supertype and all subtypes.
* Add a `discriminator` column (e.g., `user_type`) to identify the subtype.
* All subtype-specific attributes must allow **`NULL`**.

---

### Weak Entities (Double Rectangle)

* A weak entity cannot exist without its identifying owner entity.
* **Rule:** Bring the owner entity’s Primary Key into the weak entity table as a Foreign Key ($\text{FK}$).
* **Primary Key Options:**
* **Composite PK:** `(owner_id, partial_key)`.
* **Surrogate PK:** Dedicated `id` $\text{PK}$ + `owner_id (FK NOT NULL)`.



---

### Aggregation & Associative Entities

* When a relationship connects to another relationship, treat the base relationship as an **Associative Entity** (junction table with its own PK).
* Place the third entity's Primary Key as a Foreign Key ($\text{FK}$) directly inside the associative table (if 1 supervisor per record) or create a second bridge table if $M:N$.

---

## 4. Summary Matrix of SQL Constraints

| Pattern | Where is FK placed? | FK Nullability | FK Special Constraint |
| --- | --- | --- | --- |
| **$1:1$ (Mandatory)** | Mandatory side table | `NOT NULL` | `UNIQUE` |
| **$1:1$ (Optional)** | Either table | `NULL` allowed | `UNIQUE` |
| **$1:N$ (Mandatory Parent)** | "Many" ($N$) side table | `NOT NULL` | Standard FK |
| **$1:N$ (Optional Parent)** | "Many" ($N$) side table | `NULL` allowed | Standard FK |
| **$M:N$ Bridge Table** | Inside the Junction Table | `NOT NULL` | Composite `UNIQUE (FK1, FK2)` |
| **Subtype (1:1 Parent)** | Inside Subtype Table | `NOT NULL` | `UNIQUE` |

---

## 5. Senior Engineering Best Practices & Tips

1. **Uniform Key Naming:** Give every physical table its own dedicated surrogate Primary Key (`table_id` or `id`). It ensures ORM compatibility, clean REST API routing, and system decoupling.
2. **Never Store Uniqueness Solely in PKs:** When using surrogate PKs (like `enrollment_id`), always enforce business uniqueness using a **Composite Unique Constraint** (e.g., `UNIQUE (student_id, course_id, semester)`).
3. **Index Your Foreign Keys:** Relational engines do not always index foreign keys automatically. Always create explicit non-clustered indexes on FK columns to optimize search and `JOIN` performance.
4. **Enforce Integrity at the Database Level:** Application code changes, but the database outlives the code. Always enforce `NOT NULL`, `UNIQUE`, and `FOREIGN KEY` references at the schema level rather than relying solely on backend validation.