
# Test file for net-models on Linux

for test_file in $(find instances/ -maxdepth 1 -name "*.txt")
do
    echo "file $test_file :"
    ./net-models "$test_file"
done
