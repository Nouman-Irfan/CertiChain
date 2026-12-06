<div align="center">
  <img src="Screenshots/CertiChain-Banner.gif" alt="CertiChain — Secure. Verified. Trusted. Animated blockchain banner" width="100%" />
  <h1>CertiChain</h1>
  <p><strong>Blockchain-Based Certificate Verification System</strong></p>
  <p>A C++ desktop application for tamper-evident academic certificate records.</p>
  <p>
    <img alt="C++" src="https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&amp;logo=cplusplus&amp;logoColor=white" />
    <img alt="Qt 6" src="https://img.shields.io/badge/Qt%206-41CD52?style=for-the-badge&amp;logo=qt&amp;logoColor=white" />
    <img alt="SQLite" src="https://img.shields.io/badge/SQLite-003B57?style=for-the-badge&amp;logo=sqlite&amp;logoColor=white" />
    <img alt="Windows x64" src="https://img.shields.io/badge/Windows-x64-2563EB?style=for-the-badge" />
  </p>
  <p>
    <a href="https://github.com/Nouman-Irfan/CertiChain/releases/latest"><img alt="Download Windows installer" src="https://img.shields.io/badge/Download-Windows%20Installer-2563EB?style=for-the-badge&amp;logo=github&amp;logoColor=white" /></a>
  </p>
  <p><a href="#-overview">Overview</a> · <a href="#-architecture">Architecture</a> · <a href="#-installation">Installation</a> · <a href="#-build-from-source">Build from source</a> · <a href="#-release-deployment">Deployment</a></p>
</div>

---

## ✨ Overview

**CertiChain** is an educational Data Structures project that combines a custom singly linked list, SHA-256 cryptographic hashing and SQLite persistence to register academic certificates and detect changes to registered data. Its Qt Widgets interface provides administrator and guest workspaces, a blockchain explorer and a non-destructive tampering demonstration.

> **Scope:** This is a local, blockchain-inspired prototype, not a decentralized network or an independent proof of institutional authenticity.

## 🖥️ Application preview

<div align="center">
  <img src="Screenshots/Dashboard.png" alt="CertiChain administrator dashboard with five certificates and valid chain status" width="100%" />
  <br />
  <sub>Administrator dashboard · Certificate statistics and blockchain health</sub>
</div>

<details>
<summary><strong>Explore more screens</strong></summary>
<br />
<table>
<tr><td align="center" width="33%"><img src="Screenshots/Login.png" width="100%" alt="Login window" /><br /><b>Login</b></td><td align="center" width="67%"><img src="Screenshots/IssueCertificate.png" width="100%" alt="Certificate issuance form" /><br /><b>Issue certificate</b></td></tr>
<tr><td colspan="2" align="center"><img src="Screenshots/GuestPortal.png" width="100%" alt="Restricted guest portal" /><br /><b>Guest access</b></td></tr>
</table>
</details>

## 🚀 Features

| Module | Capability |
| --- | --- |
| 📊 Dashboard | Certificate count, block count and chain integrity |
| 🎓 Issue certificate | Register certificate metadata with duplicate-ID checks |
| ✅ Verify certificate | Recalculate the certificate hash and compare it against the chain |
| 📁 Records | Search and view registered blockchain records |
| 🔗 Blockchain explorer | Inspect block indices, hashes, timestamps and next pointers |
| 🛡️ System check | Run seven diagnostics including a SHA-256 test vector |
| 🧪 Tamper simulation | Compare original and modified hashes without altering stored records |
| 🔐 Authentication | First-time administrator setup, salted PBKDF2, password changes and logout |

### Access permissions

| Feature | Administrator | Guest |
| --- | :---: | :---: |
| Dashboard and verification | ✅ | ✅ |
| Issue certificates and browse all records | ✅ | — |
| Blockchain explorer and diagnostics | ✅ | — |
| Password management | ✅ | — |

## 🏗️ Architecture

```mermaid
flowchart TD
    U[User] --> L[LoginWindow]
    L --> A[AuthManager]
    A --> DB[(SQLite database)]
    L --> M[MainWindow]
    M --> CM[CertificateManager]
    CM --> D[Database]
    D --> DB
    CM --> B[Blockchain]
    B --> N[Custom singly linked list]
    N --> H[Block and SHA-256]
    CM --> C[Certificate data model]
```

### Linked list and hash connections

Each node contains its own hash, the certificate hash and the previous block hash. The `next` pointer connects it to the subsequent node.

```mermaid
flowchart LR
    HEAD((HEAD)) --> B0["Block 0<br/>Previous hash: zeros<br/>Hash: H0"]
    B0 -->|next| B1["Block 1<br/>Previous hash: H0<br/>Hash: H1"]
    B1 -->|next| B2["Block 2<br/>Previous hash: H1<br/>Hash: H2"]
    B2 -->|next| NULL((NULL))
    TAIL((TAIL)) --> B2
```

### Certificate verification workflow

```mermaid
flowchart TD
    I[Enter certificate ID] --> S{Record found?}
    S -->|No| F[Verification unsuccessful]
    S -->|Yes| V{Blockchain valid?}
    V -->|No| F
    V -->|Yes| H[Recalculate SHA-256 of certificate data]
    H --> C{Matches registered hash?}
    C -->|Yes| P[Verified]
    C -->|No| F
```

### Database model

```mermaid
erDiagram
    CERTIFICATES ||--|| BLOCKCHAIN : "registered as"
    CERTIFICATES {
        string certificate_id PK
        string student_name
        string qualification
        string institution
        string issue_date
    }
    BLOCKCHAIN {
        int block_index PK
        string certificate_id FK
        string certificate_hash
        string timestamp
        string previous_hash
        string block_hash
    }
    USERS {
        int user_id PK
        string username UK
        blob password_hash
        blob salt
        int iterations
        string role
        string created_at
    }
```

## 🧠 Data structures and security

| Concept | Implementation |
| --- | --- |
| Linked list | Custom `Block` nodes, head/tail pointers, traversal and cleanup |
| Searching | Linear search by certificate ID, O(n) |
| Chain validation | Recalculate hashes and verify link consistency, O(n) for fixed-size block data |
| Insertion | O(1) tail linking; complete issuance includes O(n) validation and duplicate checks plus database operations |
| Persistence | SQLite with prepared queries and transactional certificate/block insertion |
| Password storage | PBKDF2-HMAC-SHA256, 600,000 iterations, random 32-byte salt |
| Authorization | Administrator/guest GUI restrictions and certificate issuance guard |

## 📥 Installation

**For Windows x64 users:**

1. Open the [latest GitHub Release](https://github.com/Nouman-Irfan/CertiChain/releases/latest).
2. Download `CertiChain_Setup_v1.0.exe` from the release assets.
3. Run the installer and select a writable installation directory (the default is suitable).
4. Launch CertiChain. On first run, register an administrator with a password of at least 12 characters, or use guest mode if available.

The download becomes available once the installer is published to GitHub Releases. No Visual Studio or Qt SDK is required for a correctly deployed application; the target PC may need the Microsoft Visual C++ x64 Redistributable.

## 🛠️ Build from source

### Requirements

| Component | Configuration |
| --- | --- |
| Operating system | Windows x64 |
| IDE | Visual Studio 2026 with Desktop development with C++ |
| Compiler | Compatible MSVC x64 toolset (v143 if required by the Qt kit) |
| Qt | 6.12.1, MSVC 2022 64-bit |
| Extension | Qt Visual Studio Tools |
| Qt modules | Core, GUI, Widgets, SQL, Network |
| C++ standard | C++17 or later |
| Precompiled headers | Disabled |

### Clone and configure

```bash
git clone https://github.com/Nouman-Irfan/CertiChain.git
cd CertiChain
```

1. Register your installed Qt kit in **Extensions → Qt VS Tools → Qt Versions**, using the kit's `qmake.exe`.
2. Open `BlockchainCertificateVerification.slnx` in Visual Studio.
3. Under **Project Properties → Qt Project Settings**, select the local Qt kit and enable all five modules for Debug and Release x64.
4. Ensure `MainWindow.h` is processed by Qt MOC, `.qrc` files by Qt RCC, and `CertiChain.rc` by the Windows Resource Compiler.
5. Select **Debug | x64**, rebuild the solution and press **F5**.

If reconstructing the project manually, place the supplied headers, sources and resource files alongside the `.vcxproj` file, with `Assets/` in the same directory. The GUI is constructed programmatically; a Designer form is not required.

## 📦 Release deployment

Select **Release | x64** and rebuild. Open Command Prompt and run (adjust paths to your own installation):

```cmd
cd /d "D:\PROJECTS\BlockchainCertificateVerification\x64\Release"
"C:\Qt\6.12.1\msvc2022_64\bin\windeployqt.exe" --release BlockchainCertificateVerification.exe
```

Distribute the entire deployed folder, including Qt DLLs, `platforms/qwindows.dll` and `sqldrivers/qsqlite.dll`. Test the application outside Visual Studio. To build an installer, configure the supplied `CertiChain.iss` source/output paths if included, and compile it using Inno Setup. Exclude all existing database files from the installer.

<details>
<summary><strong>Common setup errors</strong></summary>

| Error | Solution |
| --- | --- |
| `QPasswordDigestor` missing | Enable Qt Network |
| Missing Qt DLLs | Run `windeployqt` using the matching Release kit |
| QSQLITE driver not loaded | Enable Qt SQL and deploy the SQLite plugin |
| Missing logo or icon | Check the `Assets/` paths and resource compiler settings |
| Unresolved MainWindow meta-object symbols | Check Qt MOC processing |

</details>

## 📂 Repository structure

```text
CertiChain/
├── BlockchainCertificateVerification/
│   ├── Assets/
│   ├── *.h / *.cpp
│   ├── *.qrc / CertiChain.rc
│   └── *.vcxproj / *.vcxproj.filters
├── Screenshots/
├── BlockchainCertificateVerification.slnx
└── README.md
```

## 🔒 Data and limitations

- `certificates.db` is generated beside the executable. Use a writable directory and back up the database while the application is closed.
- A fresh installation without an existing database requires first-time administrator registration. The current implementation supports one administrator account.
- Do not commit personal databases, credentials, build output or screenshots containing real student information.
- Local hash comparisons detect inconsistencies but cannot prevent a privileged attacker from rewriting the entire local database and chain. No distributed consensus or external issuer signatures are implemented.
- The tampering demo modifies only a temporary certificate object; it does not alter persistent data.

---

<div align="center">
  <img src="BlockchainCertificateVerification/Assets/icon.png" width="60" alt="CertiChain shield" />
  <p><strong>CertiChain · v1.0</strong><br />An academic Data Structures project built with C++ and Qt.</p>
  <p><a href="#certichain">Back to top ↑</a></p>
</div>
