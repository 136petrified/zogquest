/*  Created:  2026-04-14
 *  Modified: 2026-04-16
 */

#include <stdbool.h>
#include "engine.h"

int main(void) {
    WINDOW *root = engine_init();
    engine_run();
    engine_destroy(root);
    return 0;
}
