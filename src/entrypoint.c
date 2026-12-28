// We need to forward routine registration from C to Rust
// to avoid the linker removing the static library.

#include <R_ext/Rdynload.h>

void R_init_ggumap_extendr(void *dll);
void register_extendr_panic_hook(void);

void R_init_ggumap(DllInfo *dll) {
    register_extendr_panic_hook();
    R_init_ggumap_extendr(dll);
    // Only allow .Call() with the registered symbols, not with strings.
    R_forceSymbols(dll, TRUE);
}
