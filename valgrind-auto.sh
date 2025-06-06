
# Run valgrind on all instances

for test_file in $(find instances/ -maxdepth 2 -name "*.txt")
do
    echo "file $test_file :"
    valgrind --leak-check=full ./net-models "$test_file"
done
