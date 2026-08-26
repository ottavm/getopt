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
