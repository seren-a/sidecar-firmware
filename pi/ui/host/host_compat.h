// pi/ui/host/host_compat.h - force-included in the pages' host objects: glibc's <sys/types.h> has a key_t of its own
// (System V IPC), sidecar_theme.c another. The system's comes first, the page's is renamed after it. Nothing on macOS.
#if defined __linux__ && !defined __cplusplus
#include <stdlib.h>
#include <sys/types.h>
#define key_t	ui_key_t
#endif
