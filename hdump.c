#include <stdio.h>
#include <stdlib.h> // this is for atoi!
#include <string.h>
#include <ctype.h> // this is for isprint

//int add(int num1, int num2) {
//	return num1 + num2;
//}
//
//int main(int argc, char *argv[]) {
//	if (argc == 1) {
//		printf("no arguments given.");
//		return 1;
//	}
//
//	int num1 = atoi(argv[1]);
//	int num2 = atoi(argv[2]);
//	int num3 = add(num1, num2);
//	char string[12]; // 12 character string size
//	snprintf(string, sizeof(string), "%d", num3);
//	printf("%s\n", string);
//
//	return 0;
//
//}

//int main() {
//	int x = 42;
//	int *ptr = &x;
//	printf("x = %d\n", x);
//	printf("ptr = %p\n", (void*)ptr);  // address of x
//	printf("*ptr = %d\n", *ptr);       // value at address ptr
//	*ptr = 100;                        // change x via pointer
//	printf("x now = %d\n", x);
//	printf("*ptr = %d\n", *ptr);
//
//
//	return 0;
//}

//int main() {
//	char x[6] = "hello";
//	char *ptr = x;
//
//
//	while (*ptr != '\0') { // make sure to only use the single quotes here as the null-terminator is a character
//		printf("%c\n", *ptr);
//		ptr++;
//	}
//}

//int main() {
//	char string[20] = "Hello Computing!";
//	char* ptr = string; // create a pointer to the first character of string
//	while (*ptr != '\0') { // check for null terminator (* to a pointer returns the value at the memory address)
//		char total_length[90];
//		snprintf(total_length, sizeof(total_length), "%p | %c (%d)\n", (void*)ptr, *ptr, (unsigned char)*ptr); // cast ptr to void pointer -> and use %p to format the memory address
//		printf(total_length);
//		ptr++;
//	}
//	return 0;
//}

void hdump(unsigned char data[]) {
	for (size_t start_address = 0; start_address < strlen(data); start_address += 16) { // use size_t instead of int because we dont need signed ints
		char padded_base[9]; // 8 bits for the content, 9th is null terminator

		// populate the prepended lower bound of each 16 bits

		unsigned char* ptr = &data[start_address];
		snprintf(padded_base, sizeof(padded_base), "%08zx", start_address); // we could use contant 8 here but we might as well use sizeof
		printf("%s ", padded_base); // out to stdout

		// iterate for every byte
		for (size_t byte_offset = 0; byte_offset < 16; byte_offset++) {
			if ((start_address + byte_offset) > strlen(data)) {
				printf("    "); // print empty if empty
			}
			else {
				printf("%02x ", *(ptr + byte_offset));
			}
		}

		printf("  "); // whitespace hex <-a> ascii

		for (size_t byte_offset = 0; byte_offset < 16; byte_offset++) { // yes this is the same loop but for ascii this time
			if ((start_address + byte_offset) > strlen(data)) {
				printf("    "); // print nothing 
			}
			else {
				if (isprint(*(ptr + byte_offset))) {
					printf("%c", *(ptr + byte_offset));
				}
				else {
					printf(".");
				}
			}
		}

		printf("\n");

	}
}

int main(int argc, char *argv[]) {
	// syntax: 
	//	file   hdump f [filename]
	//	raw    hdump r mikeywhiston ...


	if (argc < 2) {
		printf("syntax: hdump f [filename] // hdump r [string data]");
		return 1;
	}

	if (strcmp(argv[1], "f") == 0) {
		FILE *file = fopen(argv[2], "rb");
		if (!file) {
			printf("file not found - %s %s strcmp=%s", argv[1], argv[2], strcmp(argv[1], "f") ? "1" : "0"); // not very pleasant but for debugging purposes.
			return 1;
		}
		// get the length of the file
		fseek(file, 0, SEEK_END);
		long size = ftell(file);
		fseek(file, 0, SEEK_SET);

		if (size == 0) {
			printf("file is empty");
			fclose(file);
			return 1;
		}

		unsigned char* string = malloc(size);
		if (!string) {
			printf("failed to allocate buffer");
			return 1;
		}
		size_t end_n = fread(string, 1, size, file);
		if (end_n != size) {
			printf("did not read fully");
			free(string);
			return 1;
		}
		fclose(file);
		hdump(string);
		free(string);
	}
	else if (strcmp(argv[1], "r") == 0) {
		size_t memsize = 0;
		for (int arg_index = 2; arg_index < argc; arg_index++) {
			memsize += strlen(argv[arg_index]) + 1;
		}
		
		unsigned char *buffer = malloc(memsize);
		buffer[0] = '\0';
		
		for (int arg_index = 2; arg_index < argc; arg_index++) { // yes, the same for loop
			strcat(buffer, argv[arg_index]);
			if (arg_index != argc-1) { // not equal to last
				strcat(buffer, " ");
			}
		}

		hdump(buffer);
		free(buffer);
	}
	return 0;
}