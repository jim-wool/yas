file=$1

if (gcc -o "$file" "$file".c); then
    echo "compiled successfully"
    ./"$file"
else
    echo "compilation failed"
fi