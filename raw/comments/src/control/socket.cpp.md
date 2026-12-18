# Comments of src/control/socket.cpp

Raw material, not published: the comments removed from `src/control/socket.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 34

````cpp
// namespace kinetra
````

Before: `#else`

## Line 74

````cpp
// MinGW defines FIONBIO as an unsigned long; ioctlsocket takes a long.
````

Before: `return ioctlsocket(handle, static_cast<long>(FIONBIO), &on) == 0;`

## Line 98

````cpp
// namespace
````

Before: `struct ControlSocket::State {`

## Line 134

````cpp
/// Reads what the client sent so far; when it left, takes its complete lines into `kept`
````

Before: `void read(std::vector<std::string> &kept) {`

## Line 135

````cpp
/// and drops it with the rest.
````

Before: `void read(std::vector<std::string> &kept) {`

## Line 169

````cpp
// Where send() has no MSG_NOSIGNAL (macOS, the BSDs), a client that left would raise SIGPIPE.
````

Before: `const int on = 1;`

## Line 205

````cpp
// A run restarted on the same port binds at once, even while the last one's close lingers.
````

Before: `const int on = 1;`

## Line 269

````cpp
// A client that sent its lines and left still has them run; their answers go nowhere.
````

Before: `return state.client == no_socket ? kept : state.lines();`

## Line 292

````cpp
// The client reads slower than we write: wait until it can take more.
````

Before: `fd_set writable;`

## Line 309

````cpp
// namespace kinetra
````

Before: `#endif`

## Line 326

````cpp
// namespace kinetra
````
