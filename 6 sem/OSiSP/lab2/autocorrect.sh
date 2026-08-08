#!/bin/bash

autocorrect() {
    local input_file=$1
    local output_file=$2

    awk '
    BEGIN {
        capitalize_next = 1
    }
    {
        for (i = 1; i <= NF; i++) {
            if (capitalize_next) {
                $i = toupper(substr($i, 1, 1)) substr($i, 2)
                capitalize_next = 0
            }
            if ($i ~ /[.!?]$/) {
                capitalize_next = 1
            }
        }
        print
    }
    ' "$input_file" > "$output_file"
}

if [ -z "$1" ]; then
    echo "Ошибка: Не указан входной файл."
    exit 1
fi

if [ -z "$2" ]; then
    echo "Ошибка: Не указан выходной файл."
    exit 1
fi

if [ ! -f "$1" ]; then
    echo "Ошибка: Входной файл не существует."
    exit 1
fi

autocorrect "$1" "$2"

echo "Автокоррекция завершена. Результат сохранен в $2"