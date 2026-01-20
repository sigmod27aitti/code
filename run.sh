#!/bin/bash
clear

SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
PROJECT_ROOT="$SCRIPT_DIR"

LOG_FILE="$PROJECT_ROOT/benchmark.log"
rm -f "$LOG_FILE"

DATA_FILE="$PROJECT_ROOT/data/books_data_example.txt"
QUERY_FILE="$PROJECT_ROOT/data/books_queries_example.txt"

log_and_print() {
    echo "$@" | tee -a "$LOG_FILE"
}

log_and_print "=========================================="
log_and_print "    AITTI BENCHMARK"
log_and_print "=========================================="
log_and_print ""

log_and_print "Compiling..."
cd "$PROJECT_ROOT"
make clean >> "$LOG_FILE" 2>&1
make all >> "$LOG_FILE" 2>&1

if [ $? -ne 0 ]; then
    log_and_print "Compilation failed!"
    exit 1
fi
log_and_print "Compilation successful!"
log_and_print ""

log_and_print "=========================================="
log_and_print "Running aHINT..."
log_and_print "=========================================="
"$PROJECT_ROOT/query_aHINT.exe" -e 86400 -n 8 -r 5 "$DATA_FILE" "$QUERY_FILE" 2>&1 | tee -a "$LOG_FILE"

log_and_print ""
log_and_print "=========================================="
log_and_print "Running RTree..."
log_and_print "=========================================="
"$PROJECT_ROOT/query_RTree.exe" -r 5 "$DATA_FILE" "$QUERY_FILE" 2>&1 | tee -a "$LOG_FILE"

log_and_print ""
log_and_print "=========================================="
log_and_print "Running AITTI..."
log_and_print "=========================================="
"$PROJECT_ROOT/query_AITTI.exe" -r 5 "$DATA_FILE" "$QUERY_FILE" 2>&1 | tee -a "$LOG_FILE"

log_and_print ""
log_and_print "Done!"
