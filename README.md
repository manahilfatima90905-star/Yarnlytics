YARNLYTICS — Smart Yarn Management and Project Planning System
**Create more. Waste less.**

Version: V7 | ICT Semester Project | SEECS, NUST
## 1. Project Overview
YARNLYTICS is a web-based yarn management and project planning application designed for crochet and knitting enthusiasts. It helps users estimate yarn requirements, manage their existing yarn inventory, calculate project costs and discover suitable projects based on available materials.

The primary objective of YARNLYTICS is to reduce yarn wastage, simplify craft planning and support informed purchasing decisions through computational estimation and inventory management.

The application combines a C++ backend, an interactive web interface and a SQLite database to provide an integrated craft planning platform.

##Key Features

- **Project Studio:** Recommends suitable projects based on available yarn, material, thickness and craft type.
- **Swatch Calculator:** Estimates yarn requirements using measured swatch dimensions and weight.
- **Pattern Calculator:** Calculates yarn requirements for selected project specifications.
- **Multi-Yarn Estimator:** Estimates yarn consumption, skein quantities and costs for multiple materials and colours.
- **Multi-Yarn Studio:** Generates project suggestions and allocates compatible yarn resources.
- **Yarn Stash Management:** Allows users to add, edit, remove and track yarn inventory.
- **Consumption History:** Records yarn usage and supports depleted inventory management.
- **History and Analytics:** Displays previous calculations and yarn-related statistics.
- **Project Journal:** Supports project documentation and progress tracking.
- **Toolbox:** Provides colour palette, yarn substitution and unit conversion tools.
- **Interactive Interface:** Includes responsive styling, animated visual elements and adjustable motion preferences.

## 2. Technologies Used

| Technology | Purpose |
|---|---|
| C++17 | Backend logic, calculations and algorithms |
| HTML5 | Website structure |
| CSS3 | Interface styling, responsiveness and animations |
| JavaScript | Frontend interactivity and API communication |
| SQLite | Database and persistent data management |
| Boost.Asio | Network communication |
| Boost.Beast | HTTP server and request handling |
| Boost.JSON | JSON data processing |
| CMake | Build configuration |
| vcpkg | C++ dependency management |
| Python | Automated backend and API testing |
| Docker | Application containerization |
| Caddy | Reverse proxy and authentication |
| GitHub | Source code management and version control |
| Railway | Cloud deployment and hosting |

## 3. System Architecture

The application follows a client-server architecture consisting of three primary layers:

1. **Presentation Layer:** HTML, CSS and JavaScript provide the interactive user interface.
2. **Application Layer:** The C++ backend processes HTTP requests, performs calculations and generates project recommendations.
3. **Data Layer:** SQLite stores reference records, inventory, calculation history and project information.

The frontend communicates with the backend through HTTP API requests using JSON-formatted data.

For cloud deployment, Docker packages the application, Caddy provides reverse proxy and authentication functionality, and Railway hosts the service.

## 4. Setup and Run Instructions

### Prerequisites

For local Windows execution, install:

- Microsoft Visual Studio with Desktop Development with C++.
- CMake.
- vcpkg.
- A C++17-compatible compiler.
- A modern web browser.

Python is optional and is required only for running the automated test scripts.

### Step 1: Download the Repository

Clone the repository using Git:

```
git clone https://github.com/manahilfatima90905-star/Yarnlytics.git
cd Yarnlytics
```

Alternatively, download the repository as a ZIP file from GitHub and extract its contents.

Access permission is required because the repository is private.

### Step 2: Launch the Application on Windows

Open PowerShell inside the extracted project directory and execute:

```
powershell -ExecutionPolicy Bypass -File .\Launch_YARNLYTICS.ps1
```

The provided launch script handles the local build and application startup.

Wait until the terminal indicates that the API is ready.

### Step 3: Open the Website

Open the following address in a web browser:

http://127.0.0.1:8080/

Keep the application terminal running while using the website.

To stop the local server, press Ctrl+C in the terminal.

### Linux Setup

Install a C++17-compatible compiler, CMake, the required Boost libraries and SQLite development dependencies.

From the project directory, run:

```
cmake -S . -B build
cmake --build build
./build/YarnlyticsAPI
```

Open http://127.0.0.1:8080/ in a browser.

The local API is intended for localhost use. For public hosting, use the protected deployment configuration.

## 5. Live Website

YARNLYTICS is deployed on Railway and can be accessed at:

https://yarnlytics-production.up.railway.app

The hosted application is password-protected. Login credentials are provided separately to authorized users.

Cloud deployment configuration is included in the repository. Refer to DEPLOY.md for deployment-specific instructions.

## 6. Project Structure

```
Yarnlytics/
├── web/
│   ├── index.html
│   ├── style.css
│   ├── app.js
│   ├── favicon.svg
│   └── needle.svg
├── main.cpp
├── api.cpp
├── v7.hpp
├── CMakeLists.txt
├── vcpkg.json
├── YARNLYTICS.db
├── YARNLYTICS_clean.csv
├── Launch_YARNLYTICS.ps1
├── Dockerfile
├── Caddyfile
├── start.sh
├── DEPLOY.md
├── test_backend.py
├── test_api.py
├── test_browser.py
├── test_v7.py
└── README.md
```

## 7. Calculation Methodology

The swatch-based estimation method calculates yarn requirements by determining the yarn weight per unit area of a measured fabric sample.

**Yarn density = Swatch weight / Swatch area**

**Base yarn requirement = Project area × Yarn density × Correction factor**

**Final yarn requirement = Base yarn requirement × (1 + Safety margin / 100)**

The estimated requirement is used to calculate yarn length, purchasing quantities and project costs.

The project recommendation system uses compatible reference records and available yarn quantities to suggest suitable projects while attempting to minimize unused yarn.

## 8. Testing and Verification

The project includes automated backend, API and browser test scripts.

Manual testing of the deployed application has demonstrated:

- Successful cloud deployment.
- Password-protected website access.
- Successful yarn inventory creation.
- Project Studio calculations.
- Multi-yarn estimation, including yarn weight, safety margin, skein quantity, length and cost.
- Project recommendations and shortage calculations.

Additional testing is required for complete mixed-material allocation, database persistence across redeployment and comprehensive browser compatibility.

## 9. Limitations

- Yarn requirements are estimates and may vary with individual tension, stitch technique and material properties.
- The original reference dataset contains simulated records and does not constitute independent real-world validation.
- Project recommendations depend on compatible reference data.
- The optimization algorithm is approximate and does not guarantee a globally optimal solution.
- The current hosted version uses shared demonstration access rather than separate personal user accounts.
- Cloud availability depends on the hosting plan.

## 10. Future Improvements

- Individual user accounts and personalized inventories.
- Expansion of experimentally measured reference data.
- Improved project recommendation and optimization algorithms.
- Pattern import and additional craft planning tools.
- Further accessibility and mobile interface improvements.

## 11. Development Team

- Zaib Fatima
- Hamail Ahmad
- Manahil Fatima

**School:** School of Electrical Engineering and Computer Science (SEECS)

**University:** National University of Sciences and Technology (NUST)

**Course:** Information and Communication Technology (ICT)

---

**YARNLYTICS V7**

*Create more. Waste less.*
