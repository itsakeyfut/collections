/* An integration test: it uses the library as a package that depends on
 * it would, through its public header alone. */
#include <cuno/test.h>

#include <collections/collections.h>

cuno_test("add is public") { cuno_check_eq(collections_add(2, 3), 5); }
