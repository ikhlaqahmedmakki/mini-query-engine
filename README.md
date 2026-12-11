C++ mini relational query engine that loads CSV files and executes SQL-like queries.

Mini Query Engine is a lightweight C++ tool that reads CSV datasets into memory and executes basic SQL queries featuring SELECT columns, WHERE conditions, and ORDER BY sorting.

The engine parses the input CSV file into structured column-row maps. When a query string is executed, it tokenizes the query into projection columns, filter predicates, and sorting keys, applies filters, sorts results, and displays formatted output.

1. Build the project using `make`.
2. Run the query engine: `bin/query_engine "SELECT name, age WHERE age > 25 ORDER BY name"`

`SELECT <columns> WHERE <column> <op> <value> ORDER BY <column>`

![Terminal Output](images/terminal_output.png)
