#if defined(_MSC_VER)
#define FG_MSVC
#define FG_COMPACT [[msvc::no_unique_address]]
#define FG_EMPTY_BASE __declspec(empty_bases)
#else
#if defined(__clang__)
#define FG_CLANG
#else
#define FG_GCC
#endif
#define FG_COMPACT [[no_unique_address]]
#define FG_EMPTY_BASE
#endif

#if defined(FG_CLANGD_AUTOCOMPLETE_FLAG) || defined(__INTELLISENSE__)
#define FG_AUTOCOMPLETE_FLAG
#endif

#if defined(FG_DEBUG)
#define FG_CERTIFY
#endif

#define NODE_DISCRIMINATOR 0
#define EDGE_DISCRIMINATOR 1
#define NODE_DATA_DISCRIMINATOR 2
#define EDGE_DATA_DISCRIMINATOR 3
#define NODE_ID_DISCRIMINATOR 4
#define EDGE_ID_DISCRIMINATOR 5

#define ifstorage(storage_type) if constexpr (par::storage == storage_type)
#define ifdirected if constexpr (par::directed == fg::Directed::DIRECTED)

// #define NodeData(NAME) struct NodeData#NAME
