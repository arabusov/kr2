#!/bin/bash
EO="Error: Testing error with va_args: should print 10: 10"
TMPF=$(mktemp tmpXXXXXX)
./call_error &> ${TMPF}
diff <( echo ${EO} ) ${TMPF}

if [[ $? -eq 0 ]]; then
    echo "error vargs test: passed"
else
    echo "error vars test: failed"
fi

rm -f ${TMPF}
