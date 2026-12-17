*Document Written By: Ralph Desir*

## Log Module

### Description

The Log Module provides methods for printing information to the systems logging output.

### Functions

```ruby
Log.info  *argv
Log.warn  *argv
Log.error *argv
```

Each of these log information to the systems perfered output place(e.g. `stdout` on Linux, debug output stream on Windows,
etc) but this can be changed internally via a native extension, by using `SDL_SetLogOutputFunction()` in C.

In the case of `warn` and `error`, the following messages are prepended with either *'WARNING'* or *'ERROR'*.

### Return

`nil`
