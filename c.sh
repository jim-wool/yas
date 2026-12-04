file=$1

if (gcc -o build/"$file" "$file".c -L lib -lyas); then
    echo "compiled successfully"
    ./build/"$file"
else
    echo "compilation failed"
fi