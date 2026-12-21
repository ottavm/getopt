/*
 * Author: Murilo Reis <https://github.com/ottavm/getopt>
 * 
 * This is free and unencumbered software released into the public domain.
 * 
 * Anyone is free to copy, modify, publish, use, compile, sell, or
 * distribute this software, either in source code form or as a compiled
 * binary, for any purpose, commercial or non-commercial, and by any
 * means.
 * 
 * In jurisdictions that recognize copyright laws, the author or authors
 * of this software dedicate any and all copyright interest in the
 * software to the public domain. We make this dedication for the benefit
 * of the public at large and to the detriment of our heirs and
 * successors. We intend this dedication to be an overt act of
 * relinquishment in perpetuity of all present and future rights to this
 * software under copyright law.
 * 
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
 * IN NO EVENT SHALL THE AUTHORS BE LIABLE FOR ANY CLAIM, DAMAGES OR
 * OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE,
 * ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR
 * OTHER DEALINGS IN THE SOFTWARE.
 * 
 * For more information, please refer to <https://unlicense.org>
*/

#include <stdio.h>

#define GETOPT_IMPLEMENTATION
#include "getopt.h"

int main(int argc, char *argv[])
{
	int c;
	int i;

	static const struct options opts[] = {
		{"file", required_argument, 0, 'f'},
		{"verbose", no_argument, 0, 'v'},
		{"name", optional_argument, 0, 'n'},
		{0, 0, 0, 0}
	};

	printf("argv order: ");
	for (i = 0; i < argc; ++i) {
		printf("%s ", argv[i]);
	}
	putchar('\n');

	while ((c = getopt_long(argc, argv, opts, "f:vn::h", 0)) != -1) {
		switch (c) {
		case 'h':
			printf("'h' is set!\n");
			printf("optarg: %s\n",
				(optarg != 0) ? optarg : "Not set");
			break;
		case 'v':
			printf("'verbose' is set!\n");
			printf("optarg: %s\n", optarg);
			break;
		case 'f':
			printf("'file' is set!\n");
			printf("optarg: %s\n", optarg);
			break;
		case 'n':
			printf("'name' is set!\n");
			printf("optarg: %s\n",
				(optarg != 0) ? optarg : "Not set");
			break;
		case '?':
			printf("Unrecognized option: %s\n", optarg);
			break;
		case ':':
			printf("Option '%c' requires an argument.\n", optopt);
			break;
		default:
			printf("c: %c\n", c);
			break;
		}
	}

	printf("\nargv order: ");
	for (i = 0; i < argc; ++i) {
		printf("%s ", argv[i]);
	}
	putchar('\n');


	return 0;
}
