all: hook_fwrite hooklibc

hook_fwrite: 
	gcc -g -shared -fPIC -o libhook_fwrite.so hook_fwrite.c -ldl


hooklibc: hooklibc.c
	gcc -g -o $@ $^

clean:
	rm libhook_fwrite.so hooklibc
