# Lightweight TCP Server in C

A robust, continuous TCP server implemented from scratch in C using POSIX sockets. This project demonstrates low-level network programming, kernel-space system calls, and basic HTTP protocol handling.

## 🚀 Features
* **Continuous Operation:** Utilizes an infinite event loop to sequentially handle multiple client connections without crashing.
* **Socket Port Reusability:** Implements `SO_REUSEADDR` via `setsockopt` to prevent "Zombie Port" (`TIME_WAIT`) binding errors upon server restart.
* **Cross-Client Compatibility:** Capable of handling raw TCP packets (via `netcat`) as well as standard web browser HTTP requests.
* **Defensive Programming:** Includes manual buffer null-termination to prevent memory leaks and read overflows.

## 📸 Server in Action

<img width="968" height="670" alt="Screenshot 2026-05-08 193908" src="https://github.com/user-attachments/assets/3198bc56-8b0c-462a-aaa5-19b4404bbf91" />
<img width="965" height="414" alt="Screenshot 2026-05-08 193934" src="https://github.com/user-attachments/assets/911a4454-9b20-4e80-800b-388b92641b7a" />



<img width="897" height="520" alt="Screenshot 2026-05-08 193812" src="https://github.com/user-attachments/assets/edc7c548-209f-4952-979b-9d5270140fd3" />


## 🛠️ Prerequisites
To compile and run this project, you will need a Linux-based environment (or Windows Subsystem for Linux - WSL) and the GNU Compiler Collection (GCC).

* `gcc` (Compiler)
* `netcat` (For raw TCP testing)

## ⚙️ Compilation & Setup

1. **Clone the repository:**
   ```bash
   git clone [https://github.com/YOUR_USERNAME/c-tcp-server.git](https://github.com/YOUR_USERNAME/c-tcp-server.git)
   cd c-tcp-server

   Compile the source code:


**gcc tcp_server.c -o tcp_server**
Start the server:
**./tcp_server**
The server will successfully bind and begin listening on port 8081.

**🧪 Testing the Server**
Once the server is running, you can test it using two different methods:

**Method 1:** Web Browser (HTTP)
Open any modern web browser and navigate to:

Plaintext
http://localhost:8081
The browser will successfully complete the TCP 3-way handshake, send an HTTP GET request, and render the server's HTTP 200 OK response.

**Method 2:** Netcat (Raw TCP)
Open a separate terminal window and connect directly to the socket:

**nc localhost 8081**
Type any message and press Enter. The server will intercept the raw string, log it to standard output, and return a greeting.
