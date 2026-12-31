# Backend adapter scaffold

The algorithm engine is currently a standalone C executable. This folder is reserved for the FastAPI adapter described in the project synopsis. A production adapter should call the C engine through a stable C ABI (shared library) or a subprocess protocol, validate all input, persist scenario/event records in SQLite, and return solver/certificate status.

Do not claim a live API exists yet; this is intentionally a clearly marked scaffold.
