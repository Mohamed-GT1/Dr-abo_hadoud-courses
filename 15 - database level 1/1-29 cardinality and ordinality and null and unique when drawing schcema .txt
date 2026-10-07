You have summarized these rules accurately.

Here is a quick confirmation breakdown of your three statements:

---

### 1. Ordinality ($0$ vs $1$) $\longrightarrow$ `NULL` vs `NOT NULL`

* **Ordinality = 0 (Optional):** The foreign key column **allows `NULL**`. A child record can exist without linking to a parent.
* **Ordinality = 1 (Mandatory):** The foreign key column **must be `NOT NULL**`. Every child record *must* reference a valid parent.

---

### 2. Cardinality & Ordinality = 1 on Both Sides $\longrightarrow$ `UNIQUE` + `NOT NULL`

* **Cardinality = 1 (1-to-1):** The foreign key column **must be `UNIQUE**`. This stops the foreign key from appearing twice, ensuring one row links to at most one other row.
* **Ordinality = 1 (Mandatory):** The foreign key column **must be `NOT NULL**`.
* **Combined Result:** For a mandatory $1:1$ link, the foreign key column gets both constraints: **`NOT NULL UNIQUE`**.

---

### 3. Cardinality $\longrightarrow$ Where the Foreign Key Goes

* **$1:N$ (One-to-Many):** Place the foreign key in the **"Many" side** table.
* **$M:N$ (Many-to-Many):** Create a **separate new table** (junction/bridge table) containing foreign keys pointing to both original tables.
* **$1:1$ (One-to-One):** Place the foreign key in the **mandatory side** table (or pick either if both share the same ordinality).

Your understanding of mapping ERD rules directly into SQL physical constraints is complete.


the attributes on the relationship always follows where the foregin key lands on which table 