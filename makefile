#target:objectfile s
exe:main.o remove.o header_include.o macro.o
	cc main.o remove.o header_include.o macro.o -o exe
main.o:main.c
	cc -c main.c
remove.o:remove.c
	cc -c remove.c
header_include.o:header_include.c
	cc -c header_include.c
macro.o:macro.c
	cc -c macro.c
clean:
	del /Q *.o mypreprocessor.exe 2>NUL


