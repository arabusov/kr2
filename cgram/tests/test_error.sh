#!/bin/bash
EO="Error () 1:1: Testing error with va_args: should print 10: 10"
TMPF=$(mktemp tmpXXXXXX)
./call_error &> ${TMPF}
diff <( echo ${EO} ) ${TMPF}

rm -f ${TMPF}

if [[ $? -eq 0 ]]; then
    echo "error vargs test: passed"
else
    echo "error vars test: failed"
fi

