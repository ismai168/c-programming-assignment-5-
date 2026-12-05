# Problem Statement
This project implements a lightweight client-server architecture using C and POSIX sockets. The server listens for incoming TCP connections, accepts a filename requested by the client, validates the file (checking existence and ensuring its size does not exceed 2048 characters), and returns its contents. The client connects to the server, submits the filename, and prints out the received response or error message. The server also features graceful termination handling via Unix signals (`SIGINT`).

# Describe the Solution
1. **Server Architecture (`server.c`)**:
   - Initializes a TCP socket, binds it to port `8080`, and enters a listening loop.
   - Utilizes `signal()` to catch `SIGINT` (Ctrl+C), ensuring the server socket is properly closed before exiting.
   - Upon accepting a client connection, it reads the requested filename string.
   - Uses the `stat()` system call to verify if the file exists and checks if its byte size is `<= 2048`.
   - Reads the file contents or generates an appropriate error string, sends it back to the client, and closes the individual connection socket.

2. **Client Architecture (`client.c`)**:
   - Takes a filename either as a command-line argument or via user prompt.
   - Creates a socket and connects to the loopback address (`127.0.0.1`) on port `8080`.
   - Transmits the filename string to the server and blocks until it receives the server's reply buffer, subsequently printing it to standard output.

# Pros and Cons of Your Solution

### Pros:
- **Robust Error Handling**: Gracefully handles missing files, invalid filenames, and oversized files (>2048 bytes) without crashing the server.
- **Resource Management**: Properly closes file descriptors and sockets to prevent memory leaks and port-binding issues (`SO_REUSEADDR` is implemented).
- **Graceful Shutdown**: The server handles `SIGINT` interruptions cleanly, releasing network resources immediately.

### Cons:
- **Iterative (Single-threaded) Design**: The server handles clients sequentially. If multiple clients connect simultaneously, subsequent clients must wait until the current request finishes processing.
- **Fixed Buffer Limit**: Constrained to a strict 2048-character limit per file/buffer exchange, which restricts larger files (though required by the prompt parameters).