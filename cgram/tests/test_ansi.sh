#!/bin/bash
diff <( head -417 shared/ansi.y | tail -n405 ) <( ./print_grammar )

if [[ $? -eq 0 ]]; then
    echo "grammar rules test: passed"
else
    echo "grammar rules test: failed"
fi
