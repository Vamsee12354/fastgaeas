# Contributing

## Development Environment

A Development Environment is provided through the Nix package manager. Just run ```nix develop``` and it should drop you into a shell with everything installed.

### Nix

Aside from the Development Environment, Nix also allows us to provide an easy way for reproducing various results. ...

## Code Conventions

fastgraph is written in C++20, which contains a lot of goodies and syntactical sugar, some of it good and some of it bad. When contributing to fastgraph please make sure to adhere to the following conventions.

### Do use

The following can and should be used when applicable

 - **Structured binding declaration**: Don't forget to use ```auto&``` instead of ```auto``` if possible to avoid an implicit and unnamed copy.
 - **std::vector**: While vectors impose a small overhead (a vector-object consists of 3 pointers instead of only 1 for a bare array) they are vastly more ergonomic and versatile. However, beware implicit copies.
 - **std::vector::reserve**: If the amount of items a vector will have to hold is known beforehand the memory should be allocated with a call to std::vector::reserve. Note that (as of writing) there is no constructor for std::vector that does this automatically (don't be fooled by ```std::vector<T>::vector(size_type count)``` as it does not only reserve memory, but default-construct ```count``` objects of type ```T```)
 - **std::array**: Provide value semantics for C-style arrays and disables the implicit conversion to a pointer. Since they are really only a wrapper for a static array they should incur no extra cost. Preferred over C-style arrays whenever the size is known at compile-time. Beware of implicit copies.
 - **std::move**: For data where a copy incurs non-trivial run-time cost moving data should be preferred if possible.
 - **std::span**: Prefer std::span for return values (if the container for which the span is defined remains valid) and function parameters if possible. They may save you from implicit copies. Beware however, that they are non-owning.

### Do not use:

The following should be avoided

 - **std::tuple**, **std::pair**: Since they are not trivially copyable (i.e. std::is_trivially_copyable returns false) they will be copy-constructed individually when copying a vector of them. Use a struct instead, they can also be used with structured binding declarations as well.
 - **std::cout**, **std::cin**, **std::ostream** **std::istream**, **...**: Only use for debugging purposes or if absolutely necessary
 - **std::list**: We do not want to make the cache angry. Linked lists virtually guarantee cache misses when iterating them. Avoid like the pest.
 - **std::map**, **std::set**: They are usually implemented using search-trees. Use a vector with open addressing instead.
 - **std::unordered_map**, **std::unordered_set**: The buckets are usually implemented as linked lists. Use a vector with open addressing instead.
 - **std::stack**: Uses std::deque as underlying container by default. Use a vector instead or explicitly use ```std::stack<T, std::vector<T>>```.
 - **std::function**: Big overhead for what is essentially a function-pointer. Use function-pointers instead.

 ## Compiler Flags

 The compiler flags listed in ```CMakeLists.txt``` have been carefully chosen to produce fast binaries. The following is a description of each of those flags and why they were chosen. You may add to this list only if the addition results in faster binaries.

 - **-O2**: Compiler optimization magic. O3 is known to produce slower binaries in some instances and the runtime improvements in other cases are not statistically significant.
 - **-flto**: Link-Time-Optimization. Allows the linker to do further optimization, e.g. inlining calls across library-bounds. 
 - **-fno-exceptions**: Disables exceptions. Exceptions thrown in the standard-library will instead ```abort()``` and other code using exceptions will cause a compiler error. Exceptions have a large overhead. Possibly not usable with OGDF.
 - **-march=native**: Allows for CPU-architecture specific optimization.
 - **-fomit-frame-pointer**: Frees up one extra register at the cost of making debugging a lot harder. Only used for release-builds.
 - **-mno-avx512vl**, **-mno-avx512bw**: These x86-extensions generate instructions unknown to valgrind. Debug builds should not use them. 

 The following flags were tested but did not show any or any significant improvement:
 - **-malign-data**: Neither ```abi``` nor ```cacheline``` lowered the number of cache-misses