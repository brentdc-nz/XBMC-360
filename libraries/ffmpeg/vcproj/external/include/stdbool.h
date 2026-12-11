/* stdbool.h for Xbox 360 XDK builds: its C compiler is C89, without one */
#ifndef _STDBOOL_H_XBOX360
#define _STDBOOL_H_XBOX360

#ifndef __cplusplus
/* not C99's _Bool: a value other than 0 or 1 stays as it is */
typedef unsigned char bool;
#define true  1
#define false 0
#endif

#define __bool_true_false_are_defined 1

#endif /* _STDBOOL_H_XBOX360 */
