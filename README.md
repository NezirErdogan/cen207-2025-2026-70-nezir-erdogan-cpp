# Legal Case Tracker

## Project Description

This project is a comprehensive Legal Case Management System developed as part of a Data Structures course. It provides functionality for tracking, managing, and organizing legal cases using various data structures including linked lists, hash tables, trees, graphs, and more. The system allows users to add, delete, search, and organize legal cases with features such as case scheduling, document management, and case relationship analysis.

## Features

The application includes the following key modules and functionality:

- **Case Management**: Add, delete, update, and search legal cases
- **Data Structures**: Implementation of double-linked lists, XOR linked lists, hash tables, B+ trees, stacks, queues, heaps, and graphs
- **Case Scheduling**: Sparse matrix-based date management for case scheduling
- **Document Management**: Create and search legal documents
- **Case Relationships**: Graph-based analysis of related cases using BFS and DFS algorithms
- **User Authentication**: Secure user registration and login with Huffman encoding
- **Search Functionality**: KMP algorithm for pattern matching in case titles
- **Sorting**: Heap sort for organizing cases by date

## Installation

### Required Tools

- CMake >= 3.12
- C++ Standard >= 11
- GoogleTest (for testing modules)
- Doxygen (for documentation generation)
- OpenCppCoverage (for code coverage on Windows)
- ReportGenerator (for coverage reports)
- Visual Studio Community Edition (for Windows development)
- Ninja (for WSL/Linux builds)

### Windows Installation

1. **Configure Pre-commit Hooks**: Run `1-configure-pre-commit.bat` to set up git hooks that check README.md, .gitignore, and Doxygen files, and format code with astyle.

2. **Create .gitignore**: If missing, run `2-create-git-ignore.bat` to create a .gitignore file.

3. **Install Package Managers**: Run `3-install-package-manager.bat` to install Chocolatey and Scoop package managers.

4. **Install Windows Environment**: Run `4-install-windows-environment.bat` to install required applications including CMake, Doxygen, and other dependencies.

### WSL Installation

1. Open PowerShell as administrator and enter WSL.

2. Navigate to the project folder and run `4-install-wsl-environment.sh` to set up the WSL environment.

## Usage

### Configuration Scripts

- **1-configure-pre-commit.bat**: Configures git pre-commit hooks for code formatting and validation.

- **3-install-package-manager.bat**: Installs Chocolatey and Scoop package managers on Windows.

- **4-install-windows-environment.bat**: Installs all required development tools and dependencies on Windows.

### Build Scripts

- **7-build-app-windows.bat**: Builds the application, runs tests, generates documentation, and creates coverage reports on Windows. This script performs a complete build cycle including:
  - Project cleanup
  - Doxygen documentation generation
  - Visual Studio project configuration
  - Debug and Release builds
  - Test execution
  - Code coverage analysis
  - Report generation
  - Output packaging

- **7-build-app-linux.sh**: Similar functionality for WSL/Linux environments.

- **8-build-test-windows.bat**: Runs unit tests and generates test coverage reports on Windows.

### Development Scripts

- **9-clean-configure-app-windows.bat**: Cleans previous build outputs and generates a fresh Visual Studio Community Edition project.

- **9-clean-project.bat**: Removes all build artifacts and generated files to start with a clean project state.

## Dependencies

The project requires the following dependencies:

- **CMake**: Build system configuration (>= 3.12)
- **GoogleTest**: Unit testing framework
- **Doxygen**: Documentation generation tool
- **OpenCppCoverage**: Code coverage tool for Windows
- **ReportGenerator**: Coverage report generation tool
- **Visual Studio Community Edition**: IDE and compiler for Windows
- **Ninja**: Build system for Linux/WSL
- **astyle**: Code formatting tool

## Testing

The project includes comprehensive unit tests using GoogleTest. Tests can be run using:

- **8-build-test-windows.bat**: Executes all unit tests and generates coverage reports on Windows
- **7-build-app-windows.bat**: Includes test execution as part of the full build process

Test coverage reports are automatically generated and include:
- Line coverage metrics
- Branch coverage metrics
- Method coverage metrics

Coverage reports are available in HTML format in the `docs/coveragereportlibwin/` and `docs/coveragereporttestwin/` directories.

## Support

For help and troubleshooting:

- Check the build script logs in the project root directory
- Review workflow logs in `.github/workflows/` for CI/CD issues
- Examine test result files: `testResults_windows.html` and `testResults_windows.xml`
- Check Doxygen documentation in `docs/doxygenlibwin/` and `docs/doxygentestwin/`
- Review coverage reports in `docs/coveragereportlibwin/` and `docs/coveragereporttestwin/`

## Contact

**Project Owner**: Nezir Erdoğan

**Course Repository**: This project is part of the Data Structures course (CEN207) template repository.

## Acknowledgments

This project template and structure were provided by the course instructor. The template repository serves as the foundation for the project structure, build system configuration, and testing framework setup.
