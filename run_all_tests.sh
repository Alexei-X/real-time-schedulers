#!/usr/bin/env bash

set -uo pipefail

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$PROJECT_DIR"

BINARY="$PROJECT_DIR/build/bin/project"
LOG_DIR="$PROJECT_DIR/test-results"
RESULT_FILE="$LOG_DIR/results.csv"

schedulers=("edf" "rm" "dm")
sortings=("du" "iu")
heuristics=("ff" "bf" "nf" "wf")

make || exit 1
mkdir -p "$LOG_DIR"
printf 'task_file,scheduler,cores,heuristic,sorting,exit_code\n' > "$RESULT_FILE"

mapfile -d '' task_files < <(find tests -type f -print0 | sort -z)

for task_file in "${task_files[@]}"; do
    for scheduler in "${schedulers[@]}"; do
        for cores in 1 2 3 4; do
            for heuristic in "${heuristics[@]}"; do
                for sorting in "${sortings[@]}"; do
                    safe_name="${task_file//\//_}"
                    log_file="$LOG_DIR/${safe_name}_${scheduler}_${cores}_${heuristic}_${sorting}.log"

                    set +e
                    "$BINARY" "$task_file" \
                        -a "$scheduler" \
                        -m "$cores" \
                        -h "$heuristic" \
                        -s "$sorting" \
                        >"$log_file" 2>&1
                    exit_code=$?
                    set -e

                    printf '%s,%s,%d,%s,%s,%d\n' \
                        "$task_file" "$scheduler" "$cores" \
                        "$heuristic" "$sorting" "$exit_code" \
                        >>"$RESULT_FILE"

                    if (( exit_code >= 128 && exit_code <= 255)); then
                        signal=$((exit_code - 128))

                        echo "Process terminated by signal $signal at: $task_file" >&2
                        echo "Scheduler=$scheduler cores=$cores heuristic=$heuristic sorting=$sorting" >&2
                        echo "Details: $log_file" >&2
                        exit "$exit_code"
                    else
                        rm -f "$log_file"
                    fi
                done
            done
        done
    done
done