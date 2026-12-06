client.exe : client.o dll.o hash.o
	gcc client.o dll.o hash.o -o client.exe 

client.o : client.c dll.h hash.h
	gcc -Wall -Wextra -c client.c 

dll.o : dll.c dll.h hash.h
	gcc -Wall -Wextra -c dll.c 

hash.o : hash.c hash.h dll.h
	gcc -Wall -Wextra -c hash.c