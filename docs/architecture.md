# Database Engine Architecture

The database engine is divided into three major parts:

1. SQL Processing
   - SQL Shell
   - Lexer
   - Parser
   - Abstract Syntax Tree
   - Semantic Analyzer
   - Catalog Manager
   - Query Planner
   - Query Executor

2. Storage Engine
   - Storage Manager
   - Table Storage
   - Index Manager (B+ Tree)
   - Buffer Pool Manager
   - Disk Manager

3. Transaction and Recovery
   - Transaction Manager
   - WAL Manager
   - Recovery Manager

Implementation will proceed incrementally, starting with basic
data types and row representation.
