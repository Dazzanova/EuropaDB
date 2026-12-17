<h1 align="center">EuropaDB</h1>

<p align="center">
  <em>Understanding database internals by building a simple database from scratch in C++.</em>
</p>

## Architecture

The system follows the standard format, from SQL query to persistent storage. Plan is to add features like B+ tree visualizer, storage inspector, comparison with sqlite and more later on. 

A query travels from the SQL shell through parsing, analysis and planning, then the executor reads and writes pages through the storage engine. Write-ahead logging handles recovery.


```mermaid
flowchart TB
    subgraph Frontend["1. SQL Frontend"]
        direction LR
        User["User"] --> CLI["SQL Shell / CLI"] --> Lexer["Lexer"] --> Parser["Parser"] --> AST["AST"]
    end

    subgraph Execution["2. Query Execution"]
        direction LR
        Catalog["Catalog Manager<br/>Schemas, Index Metadata"] <--> Analyzer["Semantic Analyzer"]
        Analyzer --> Planner["Query Planner"] --> Executor["Query Executor"]
    end

    subgraph Storage["3. Storage Engine"]
        direction LR
        SM["Storage Manager"] --> TableStorage["Table Storage<br/>Slotted Pages"]
        SM --> IndexManager["Index Manager<br/>B+ Tree"]
        TableStorage --> BufferPool["Buffer Pool Manager"]
        IndexManager --> BufferPool
        BufferPool <--> DiskManager["Disk Manager"]
        DiskManager <--> DBFile[("Database File<br/>.db")]
    end

    subgraph Reliability["4. Transaction and Recovery"]
        direction LR
        TM["Transaction Manager"] --> WALManager["WAL Manager"] --> WALFile[("WAL File<br/>.wal")] --> Recovery["Recovery Manager"]
    end

    Frontend --> Execution
    Execution --> Storage
    Execution -. "Transaction control" .-> Reliability
    Storage -. "Record page changes" .-> Reliability
    Reliability -. "Restore database state" .-> Storage

    classDef frontend fill:#e8f1ff,stroke:#3973ac,color:#172b4d
    classDef execution fill:#e9f7ef,stroke:#36865b,color:#173d2b
    classDef storage fill:#fff4df,stroke:#c58a2b,color:#593b0c
    classDef reliability fill:#f5eaff,stroke:#8b5bb5,color:#38204d
    classDef disk fill:#eeeeee,stroke:#666,color:#222

    class User,CLI,Lexer,Parser,AST frontend
    class Catalog,Analyzer,Planner,Executor execution
    class SM,TableStorage,IndexManager,BufferPool storage
    class TM,WALManager,Recovery reliability
    class DiskManager,DBFile,WALFile disk
```
