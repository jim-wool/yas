echo "compiling to object file..."
if (gcc -c src/*.c -o libyas.o -Wall); then
    echo "archiving..."
    ar rcs libyas.a libyas.o
    echo "cleaning up..."
    rm libyas.o
    mv libyas.a -t lib
else
    echo "compilation failed, exiting..."
    exit 1
fi