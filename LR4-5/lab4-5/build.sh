set -e
cd "$(dirname "$0")"
nasm -f elf64 -g -F dwarf part1/task1.asm -o part1/task1.o
gcc -g -no-pie part1/task1.o -o part1/task1
nasm -f elf64 -g -F dwarf part2/replace.asm -o part2/replace.o
gcc -g -Wall -Wextra -no-pie part2/main.c part2/replace.o -o part2/lab2
echo "Build OK"
