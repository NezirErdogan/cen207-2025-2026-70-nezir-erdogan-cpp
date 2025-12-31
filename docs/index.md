# Legal Case Tracker

## Project Description

This project is a comprehensive Legal Case Management System developed as part of a Data Structures course. It provides functionality for tracking, managing, and organizing legal cases using various data structures including linked lists, hash tables, trees, graphs, and more. The system allows users to add, delete, search, and organize legal cases with features such as case scheduling, document management, and case relationship analysis.

This project demonstrates the use of CMake with CTest for building and testing, combines Doxygen documentation generation, and includes comprehensive test coverage reports.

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

### Requirements

- CMake >= 3.12
- C++ Standard >= 11
- GoogleTest (for testing modules)
- Doxygen (for documentation generation)
- OpenCppCoverage (for code coverage on Windows)
- ReportGenerator (for coverage reports)
- Visual Studio Community Edition (for Windows Generator)
- Ninja (for WSL/Linux)

### Setup Development Environment

#### Step-1 (Run on Windows, Can Effect on WSL)

Run `1-configure-git-hooks.bat` file to copy pre-commit script to `.git/hooks` that checks README.md, .gitignore and Doxygen files. Also formats code with astyle tool.

#### Step-2 (Run on Windows, Can Effect on WSL)

If .gitignore is missing then you can create .gitignore with `2-create-git-ignore.bat` file. Run this file.

#### Step-3 (Only Windows)

Install package managers that we will use to install applications. Run `3-install-package-manager.bat` to install Chocolatey and Scoop package managers.

#### Step-4 (Only Windows)

Run `4-install-windows-enviroment.bat` to install required applications including CMake, Doxygen, OpenCppCoverage, ReportGenerator, and other dependencies.

#### Step-5 (Only WSL)

Open PowerShell as administrator and enter WSL, then go to project folder and run `4-install-wsl-environment.sh` to setup WSL environment.

## Usage

### Generate Development Environment

You can run `9-clean-configure-app-windows.bat` to generate Visual Studio Community Edition Project of this file. Or you can use CMake project development with Visual Studio Community Edition.

### Build, Test and Package Application on Windows

Run `7-build-app-windows.bat` to build, test and generate packed binaries for your application on Windows.

**Operation Completed in 11-15 minutes.**

This script performs a complete build cycle including:
- Clean project outputs
- Create required folders
- Run Doxygen for documentation
- Run Coverxygen for document coverage report
- Run Report Generator for Documentation Coverage Report
- Configure project for Visual Studio Community Edition
- Build Project Debug and Release
- Install/Copy Required Library and Headers
- Run Tests
- Run OpenCppCoverage for Coverage Data Collection
- Run ReportGenerator for Test Coverage Report
- Copy output report to webpage folder
- Run MkDocs to build webpage
- Compress outputs to release folder, everything is ready for deployment

Also you can run `7-build-doc-windows.bat` to only generate documentation and `8-build-test-windows.bat` to only test application.

### Build, Test and Package Application on WSL

Run `7-build-app-linux.sh` to build, test and generate packed binaries for your application on WSL environment.

We are running WSL on Windows 10 to solve our virtual machine problem. We make cross-platform development. After development before commit we run and test app on Windows and WSL with these scripts. To run on WSL you need to install WSL first.

You can use our public notes:
- https://github.com/coruhtech/vs-docker-wsl-cpp-development
- [GitHub - ucoruh/ns3-wsl-win10-setup: ns3 windows 10 WSL2 setup and usage](https://github.com/ucoruh/ns3-wsl-win10-setup)

After WSL installation, right click and open WSL bash and run `7-build-app-linux.sh`. This will provide similar tasks with Windows and will generate report and libraries on release folder.

### Clean Project

You can run `9-clean-project.bat` to clean project outputs.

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
- **MkDocs**: Documentation website generator
- **Coverxygen**: Documentation coverage analysis tool
- **LCOV**: Code coverage tool for Linux/macOS

## Testing

The project includes comprehensive unit tests using GoogleTest. Tests can be run using:

- **8-build-test-windows.bat**: Executes all unit tests and generates coverage reports on Windows
- **7-build-app-windows.bat**: Includes test execution as part of the full build process
- **7-build-app-linux.sh**: Runs tests on WSL/Linux environment

Test coverage reports are automatically generated and include:
- Line coverage metrics
- Branch coverage metrics
- Method coverage metrics

Coverage reports are available in HTML format in the `docs/coveragereportlibwin/` and `docs/coveragereporttestwin/` directories.

### Install Test Results to HTML Converter

We are using [GitHub - inorton/junit2html: Turn Junit XML reports into self contained HTML reports](https://github.com/inorton/junit2html) to convert junit XML formatted test results to HTML page for reporting. We also store logs during test. Use following commands to install this module with pip:

```bash
pip install junit2html
```

## Support

For help and troubleshooting:

- Check the build script logs in the project root directory
- Review workflow logs in `.github/workflows/` for CI/CD issues
- Examine test result files: `testResults_windows.html` and `testResults_windows.xml`
- Check Doxygen documentation in `docs/doxygenlibwin/` and `docs/doxygentestwin/`
- Review coverage reports in `docs/coveragereportlibwin/` and `docs/coveragereporttestwin/`

## Contact

**Project Owner**: Nezir Erdoğan

## Acknowledgments

This project was developed as part of the Data Structures course (CEN207) and demonstrates the implementation of various data structures and algorithms in a practical legal case management system.

## Supported Platforms

![Ubuntu badge](assets/badge-ubuntu.svg)

![macOS badge](assets/badge-macos.svg)

![Windows badge](assets/badge-windows.svg)

### Test Coverage Ratios

> **Note**: There is a known bug on Doxygen. Following badges are in different folder but have same name. For this reason in Doxygen HTML report, same image is used for all content. [Images with same name overwrite each other in output directory · Issue #8362 · doxygen/doxygen · GitHub](https://github.com/doxygen/doxygen/issues/8362). README.md and WebPage show correct badges.

| Coverage Type | Windows OS                                                             | Linux OS (WSL-Ubuntu 20.04)                                              |
| ------------- | ---------------------------------------------------------------------- | ------------------------------------------------------------------------ |
| Line Based    | ![Line Coverage](assets/codecoveragelibwin/badge_linecoverage.svg)     | ![Line Coverage](assets/codecoverageliblinux/badge_linecoverage.svg)     |
| Branch Based  | ![Branch Coverage](assets/codecoveragelibwin/badge_branchcoverage.svg) | ![Branch Coverage](assets/codecoverageliblinux/badge_branchcoverage.svg) |
| Method Based  | ![Method Coverage](assets/codecoveragelibwin/badge_methodcoverage.svg)  | ![Method Coverage](assets/codecoverageliblinux/badge_methodcoverage.svg) |

### Documentation Coverage Ratios

|                    | Windows OS                                                        | Linux OS (WSL-Ubuntu 20.04)                                         |
| ------------------ | ----------------------------------------------------------------- | ------------------------------------------------------------------- |
| **Coverage Ratio** | ![Line Coverage](assets/doccoveragelibwin/badge_linecoverage.svg) | ![Line Coverage](assets/doccoverageliblinux/badge_linecoverage.svg) |

### GitHub Actions

This project is also compiled and tested with GitHub Actions. If there is a missing setup or problem, follow GitHub Action script for both Windows, macOS, and Linux under `.github/workflows/cpp.yml`.

GitHub Actions take too much time (more than 1 hour) to complete build for Windows, macOS, and Linux. Also, it's a paid operation. For this reason, we use offline batch scripts that are easy to use.
