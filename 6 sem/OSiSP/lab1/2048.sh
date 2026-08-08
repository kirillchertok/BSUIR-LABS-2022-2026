#!/bin/bash

declare -A board
score=0
highscore=0
highscore_file="2048_highscore.txt"

if [[ -f "$highscore_file" ]]; then
    highscore=$(<"$highscore_file")
fi

initialize_board() {
    for ((i=0; i<4; i++)); do
        for ((j=0; j<4; j++)); do
            board[$i,$j]=0
        done
    done
    add_random_tile
    add_random_tile
}

add_random_tile() {
    local empty_cells=()
    for ((i=0; i<4; i++)); do
        for ((j=0; j<4; j++)); do
            if [[ ${board[$i,$j]} -eq 0 ]]; then
                empty_cells+=("$i,$j")
            fi
        done
    done
    if [[ ${#empty_cells[@]} -gt 0 ]]; then
        local random_cell=${empty_cells[$RANDOM % ${#empty_cells[@]}]}
        board[${random_cell}]=$((RANDOM % 10 == 0 ? 4 : 2))
    fi
}

print_board() {
    clear
    echo "Score: $score"
    echo "High Score: $highscore"
    echo "---------------------"
    for ((i=0; i<4; i++)); do
        for ((j=0; j<4; j++)); do
            printf "|%4d" ${board[$i,$j]}
        done
        echo "|"
        echo "---------------------"
    done
}

move_left() {
    for ((i=0; i<4; i++)); do
        for ((j=1; j<4; j++)); do
            if [[ ${board[$i,$j]} -ne 0 ]]; then
                local k=$j
                while [[ $k -gt 0 && ${board[$i,$((k-1))]} -eq 0 ]]; do
                    board[$i,$((k-1))]=${board[$i,$k]}
                    board[$i,$k]=0
                    ((k--))
                done
                if [[ $k -gt 0 && ${board[$i,$((k-1))]} -eq ${board[$i,$k]} ]]; then
                    board[$i,$((k-1))]=$((board[$i,$((k-1))] * 2))
                    ((score+=${board[$i,$((k-1))]}))
                    board[$i,$k]=0
                fi
            fi
        done
    done
}

move_right() {
    for ((i=0; i<4; i++)); do
        for ((j=2; j>=0; j--)); do
            if [[ ${board[$i,$j]} -ne 0 ]]; then
                local k=$j
                while [[ $k -lt 3 && ${board[$i,$((k+1))]} -eq 0 ]]; do
                    board[$i,$((k+1))]=${board[$i,$k]}
                    board[$i,$k]=0
                    ((k++))
                done
                if [[ $k -lt 3 && ${board[$i,$((k+1))]} -eq ${board[$i,$k]} ]]; then
                    board[$i,$((k+1))]=$((board[$i,$((k+1))] * 2))
                    ((score+=${board[$i,$((k+1))]}))
                    board[$i,$k]=0
                fi
            fi
        done
    done
}


move_up() {
    for ((j=0; j<4; j++)); do
        for ((i=1; i<4; i++)); do
            if [[ ${board[$i,$j]} -ne 0 ]]; then
                local k=$i
                while [[ $k -gt 0 && ${board[$((k-1)),$j]} -eq 0 ]]; do
                    board[$((k-1)),$j]=${board[$k,$j]}
                    board[$k,$j]=0
                    ((k--))
                done
                if [[ $k -gt 0 && ${board[$((k-1)),$j]} -eq ${board[$k,$j]} ]]; then
                    board[$((k-1)),$j]=$((board[$((k-1)),$j] * 2))
                    ((score+=${board[$((k-1)),$j]}))
                    board[$k,$j]=0
                fi
            fi
        done
    done
}

move_down() {
    for ((j=0; j<4; j++)); do
        for ((i=2; i>=0; i--)); do
            if [[ ${board[$i,$j]} -ne 0 ]]; then
                local k=$i
                while [[ $k -lt 3 && ${board[$((k+1)),$j]} -eq 0 ]]; do
                    board[$((k+1)),$j]=${board[$k,$j]}
                    board[$k,$j]=0
                    ((k++))
                done
                if [[ $k -lt 3 && ${board[$((k+1)),$j]} -eq ${board[$k,$j]} ]]; then
                    board[$((k+1)),$j]=$((board[$((k+1)),$j] * 2))
                    ((score+=${board[$((k+1)),$j]}))
                    board[$k,$j]=0
                fi
            fi
        done
    done
}

check_game_over() {
    for ((i=0; i<4; i++)); do
        for ((j=0; j<4; j++)); do
            if [[ ${board[$i,$j]} -eq 0 ]]; then
                return 1
            fi
        done
    done
    for ((i=0; i<4; i++)); do
        for ((j=0; j<3; j++)); do
            if [[ ${board[$i,$j]} -eq ${board[$i,$((j+1))]} ]]; then
                return 1
            fi
        done
    done
    for ((j=0; j<4; j++)); do
        for ((i=0; i<3; i++)); do
            if [[ ${board[$i,$j]} -eq ${board[$((i+1)),$j]} ]]; then
                return 1
            fi
        done
    done
    return 0
}

save_highscore() {
    if [[ $score -gt $highscore ]]; then
        highscore=$score
        echo $highscore > "$highscore_file"
    fi
}

initialize_board
while true; do
    print_board
    read -n 1 -s direction
    case $direction in
        w) move_up ;;
        s) move_down ;;
        a) move_left ;;
        d) move_right ;;
        q) echo "Game Over!"
           save_highscore 
           break
           ;;
    esac
    add_random_tile
    if check_game_over; then
        print_board
        echo "Game Over!"
        save_highscore
        break
    fi
done