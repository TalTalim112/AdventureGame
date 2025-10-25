# Documentation Index

Welcome to the Adventure Game technical documentation! This folder contains comprehensive documentation about the codebase, architecture, and development practices.

## Documentation Structure

### For New Developers

Start here if you're new to the project:

1. **[GettingStarted.md](GettingStarted.md)** - Developer onboarding guide
   - Installing SFML
   - Building the project
   - Making your first change
   - Development workflow

### Core Documentation

#### System Architecture

2. **[Architecture.md](Architecture.md)** - Overall system architecture
   - High-level architecture overview
   - Design patterns used
   - Core systems breakdown
   - Data flow diagrams
   - Future architecture plans
   - Performance considerations

#### Code & Logic Details

3. **[GameLoop.md](GameLoop.md)** - Game loop implementation
   - Delta time explained
   - Event handling vs polling
   - Update phase breakdown
   - Render pipeline
   - Frame rate management
   - Timing diagrams

4. **[PlayerSystem.md](PlayerSystem.md)** - Player class deep dive
   - Class architecture
   - Movement system details
   - Input processing
   - Physics calculations
   - Code walkthrough with examples
   - Common bugs & solutions

#### Development Standards

5. **[CodeConventions.md](CodeConventions.md)** - Coding standards
   - Naming conventions (PascalCase, camelCase, m_ prefix)
   - Code formatting rules
   - Comment guidelines
   - C++ best practices
   - Git commit message format
   - Code review checklist

## Quick Reference

### Common Tasks

| Task | Documentation |
|------|---------------|
| Set up dev environment | [GettingStarted.md](GettingStarted.md#installing-sfml) |
| Build the game | [GettingStarted.md](GettingStarted.md#building-the-game) |
| Understand game loop | [GameLoop.md](GameLoop.md) |
| Modify player behavior | [PlayerSystem.md](PlayerSystem.md) |
| Follow naming rules | [CodeConventions.md](CodeConventions.md#naming-conventions) |
| Add new system | [Architecture.md](Architecture.md#design-patterns) |

### Key Concepts

| Concept | Where to Learn |
|---------|----------------|
| Delta time | [GameLoop.md - Delta Time](GameLoop.md#phase-1-delta-time-calculation) |
| Vector normalization | [PlayerSystem.md - Movement](PlayerSystem.md#step-3-normalize-diagonal-movement) |
| Event vs polling input | [GameLoop.md - Event Handling](GameLoop.md#event-vs-polling) |
| Const correctness | [CodeConventions.md - C++ Best Practices](CodeConventions.md#const-correctness) |
| Frame rate independence | [GameLoop.md - Fixed vs Variable Time Step](GameLoop.md#fixed-vs-variable-time-step) |

## Documentation Philosophy

Our documentation emphasizes:

1. **Code & Logic Focus**: Deep explanations of how things work
2. **Architecture Clarity**: Clear system design and patterns
3. **Beginner-Friendly**: Assumes minimal prior knowledge
4. **Visual Aids**: Diagrams, flowcharts, and examples
5. **Practical Examples**: Real code snippets from the project
6. **Why, Not Just What**: Explains rationale behind decisions

## Reading Guide

### For Beginners

**Recommended reading order**:

1. [GettingStarted.md](GettingStarted.md) - Set up your environment
2. [CodeConventions.md](CodeConventions.md) - Learn the code style
3. [PlayerSystem.md](PlayerSystem.md) - Understand a complete system
4. [GameLoop.md](GameLoop.md) - See how it all fits together
5. [Architecture.md](Architecture.md) - Big picture view

**Learning approach**:
- Read one section at a time
- Try the examples in the actual codebase
- Modify code to test your understanding
- Come back to reference as needed

### For Experienced Developers

**Quick start**:

1. [Architecture.md](Architecture.md) - System overview
2. [CodeConventions.md](CodeConventions.md) - Coding standards
3. Code files - Jump into implementation

**Reference use**:
- Check conventions when unsure about style
- Review system docs before modifying major components
- Use as reference during code reviews

## Code Examples in Documentation

All code examples reference actual project files with line numbers:

```cpp
// Example from Player.cpp:59-64
float length = std::sqrt(m_velocity.x * m_velocity.x +
                         m_velocity.y * m_velocity.y);
if (length != 0.0f) {
    m_velocity.x /= length;
    m_velocity.y /= length;
}
```

**File references format**: `[filename.cpp:line](../path/to/file.cpp#Lline)`

This allows you to:
- Quickly jump to referenced code
- Verify examples are current
- See context around examples

## Diagrams & Visual Aids

Documentation includes:

- **ASCII diagrams**: System architecture, data flow
- **Code flowcharts**: Logic flow visualization
- **Timing diagrams**: Frame-by-frame breakdowns
- **Class diagrams**: Object relationships

Example:
```
Frame Timeline:
├─ 0ms:   deltaTime calculated
├─ 1ms:   Events processed
├─ 5ms:   Update complete
├─ 15ms:  Render complete
└─ 16ms:  Frame displayed
```

## Keeping Documentation Updated

**When to update documentation**:

- Adding new major system → Update [Architecture.md](Architecture.md)
- Changing code style → Update [CodeConventions.md](CodeConventions.md)
- Modifying core loop → Update [GameLoop.md](GameLoop.md)
- Changing player system → Update [PlayerSystem.md](PlayerSystem.md)

**How to update**:

1. Make code changes first
2. Update relevant documentation
3. Verify code references (file:line) are correct
4. Update "Last Updated" date at bottom of file
5. Commit code and docs together

**Documentation standard**: Code without documentation is incomplete!

## Contributing to Documentation

### Writing Style

- **Clear and concise**: Short sentences, simple words
- **Beginner-friendly**: Explain jargon and concepts
- **Example-driven**: Show, don't just tell
- **Well-structured**: Use headings, tables, lists
- **Visual**: Include diagrams where helpful

### Documentation Template

```markdown
# System Name Documentation

## Overview
Brief description of what this document covers.

## Core Concepts
Main ideas explained simply.

## Implementation Details
How it actually works, with code examples.

## Common Issues
Bugs, gotchas, solutions.

## Future Plans
What's coming next.

**Last Updated**: YYYY-MM-DD
```

## Additional Resources

### External Documentation

- **SFML Tutorials**: https://www.sfml-dev.org/tutorials/2.5/
- **SFML API Reference**: https://www.sfml-dev.org/documentation/2.5.1/
- **Game Programming Patterns**: https://gameprogrammingpatterns.com/
- **Learn C++**: https://www.learncpp.com/

### Project Files

- **[Main README](../README.md)**: Project overview, build instructions
- **[Source Code](../src/)**: Implementation files
- **[Headers](../include/)**: Class definitions
- **[CMakeLists.txt](../CMakeLists.txt)**: Build configuration

## Version History

| Version | Date | Changes |
|---------|------|---------|
| 1.0 | 2025-10-24 | Initial documentation set created |

## Feedback

Found an issue or have a suggestion for the documentation?

- **Unclear explanation?** Let us know which section
- **Missing information?** Tell us what you'd like to see
- **Error in code?** Point out the specific example
- **Broken link?** Report the file and link

Good documentation helps everyone. Your feedback makes it better!

---

**Last Updated**: 2025-10-24

**Documentation Coverage**:
- [x] Getting Started Guide
- [x] Architecture Documentation
- [x] Game Loop Details
- [x] Player System Deep Dive
- [x] Code Conventions
- [ ] Tile System (coming next)
- [ ] Collision System (future)
- [ ] NPC/Dialogue System (future)
- [ ] Asset Pipeline (future)
