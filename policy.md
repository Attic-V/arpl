# Module Access Policy

## Purpose

This policy defines rules for how modules in the project may interact. This is to
ensure:

- loose coupling between modules
- testability
- clear dependency graphs

## Definitions

This section establishes some vocabulary used throughout the document.

- **Parent Module:** A module that orchestrates or composes functionality from
child modules. It serves as the container for its children.

- **Child Module:** A module that is contained/nested within a parent module. It
provides functionality that the parent can invoke. Children are governed by
their parent and cannot exist independently.

- **Sibling Module:** Modules that share the same parent.

- **Public API:** The header file a module exposes for external use. This defines
the contract by which other modules can interact with it.

- **Access:** The ability of one module to use another's public API. Access is
defined in terms of visibility, invocation, or ownership.

### Access Levels

- **Level 0: No Access**\
A module is completely invisible outside its parent.\
*Example:* Given a module A and a module B where A is the parent of B and B has
internal helpers that A cannot directly see or use, we would say that A has
Level 0 access to the internal helpers of B.

- **Level 1: API Visibility**\
A module can see another's types and interfaces but cannot invoke functions or
create objects.\
*Example:* Given a module A and a module B where A and B are siblings and A can
see the function N defined in B's public API but is not allowed to invoke it, we
say that A has Level 1 access to B.

- **Level 2: Invocation & Ownership**\
A module can call another's public API functions and manage objects defined in
that API.\
*Example:* Given a modules A, B, and C where A is the parent of B and where B
exposes N and C exposes M(N), if the parent is able to instantiate N or pass it
into M(N) then we would consider A to have Level 2 access to B.

## Rules

All modules are considered to have **Level 0** access to all other modules
unless stated otherwise below.

- **Parent to Child**\
Parents may access children at **Level 2.**\
A parent can call a child's public API and manage its objects.

- **Child to Parent**\
Children may access their parent at **Level 1.**\
A child can see types or interfaces defined by the parent but cannot
directly invoke functions or instantiate objects.

- **Sibling to Sibling**\
Siblings may access each other at **Level 1.**\
Siblings can see each other's types but cannot invoke functions or
instantiate objects.
