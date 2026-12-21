#include "error.h"

int main(void)
{
        error("Testing error with va_args: should print 10: %d", 10);
        return 0; /* never reaches */
}
