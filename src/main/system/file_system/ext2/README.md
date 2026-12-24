# ext2 backend

Read-only ext2 metadata, directory and file traversal. Path lookup follows
symbolic links (absolute and relative), with an eight-link recursion limit to
prevent cycles. Creation and metadata mutation are not implemented.
