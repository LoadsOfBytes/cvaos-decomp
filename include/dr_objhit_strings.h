#ifndef GUARD_DR_OBJHIT_STRINGS_H
#define GUARD_DR_OBJHIT_STRINGS_H

/*
 * The string constants of the original header graph/dr_objhit.h (the __FILE__ of
 * its asserts and "obj_"). The original compiler emitted a copy of them into the
 * data of every file that included the header; nothing refers to these copies.
 * String constants are word-aligned, hence the attribute.
 */
#define DR_OBJHIT_STRINGS(name) \
    const char name##File[] __attribute__((aligned(4))) = "../../graph/dr_objhit.h"; \
    const char name##Obj[] __attribute__((aligned(4))) = "obj_"

#endif /* GUARD_DR_OBJHIT_STRINGS_H */
