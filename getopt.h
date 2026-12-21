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

#ifndef GETOPT_H
#define GETOPT_H

#define no_argument 0
#define required_argument 1
#define optional_argument 2

struct options {
	const char *name;
	int has_arg;
	int *flag;
	int val;
};

extern char *optarg;
extern int optind;
extern int optopt;

int getopt(int argc, char *argv[], const char *optstring);
int getopt_long(int argc, char *argv[], const struct options *options,
		const char *optstring, int *lindex);

int getopt_long_only(int argc, char *argv[], const struct options *options,
		     int *lindex);

#ifdef GETOPT_IMPLEMENTATION

char *optarg = 0;
int optind = 1;
int optopt = 0;

static int getopt_strncmp(const char *str1, const char *str2,
			  unsigned int len)
{
	while (len > 0) {
		if (*str1 != *str2)
			return (unsigned char)*str1 - (unsigned char)*str2;

		if (*str1 == 0)
			return 0;

		str1++;
		str2++;
		len--;
	}

	return 0;
}

static void permute(int argc, char *argv[], int src)
{
	int i;
	char *temp;

	temp = argv[src];
	for (i = src; i < argc - 1; ++i)
		argv[i] = argv[i+1];
	argv[argc-1] = temp;
}

int getopt_long(int argc, char *argv[], const struct options *options,
		const char *optstring, int *lindex)
{
	int occurs = 0;
	int loptind;
	int i;
	unsigned int arglen;
	static int opt_moved = 0;
	char *arg;
	const struct options *option;

	if (optind >= argc - opt_moved)
		return -1;

	if (!argv[optind])
		return -1;

	arg = argv[optind];

	if (*arg == 0) {
		optind++;
		return getopt_long(argc, argv, options, optstring, lindex);
	}

	if (*arg != '-') {
		permute(argc, argv, optind);
		opt_moved++;
		return getopt_long(argc, argv, options, optstring, lindex);
	}

	if ((arg[0] == '-') && (arg[1] != '-'))
		return getopt(argc, argv, optstring);

	arg += 2;
	for (arglen = 0; (arg[arglen] != '=') && arg[arglen]; ++arglen);

	option = 0;
	i = 0;
	while (options->name) {
		if (!getopt_strncmp(arg, options->name, arglen)) {
			occurs++;
			loptind = i;
			option = options;
		}
		options++;
		i++;
	}

	optarg = 0;
	if ((occurs <= 0) || (occurs > 1)) {
		optind++;
		optarg = arg;
		return '?';
	}

	if (lindex)
		*lindex = loptind;

	if (option->has_arg == no_argument) {
		optind++;
		goto done;
	}

	if (option->has_arg == optional_argument) {
		if ((*(arg+arglen) == '=') && (*(arg+arglen+1))) {
			optarg = arg+arglen+1;
		} else if (argv[optind+1] && argv[optind+1][0]) {
			optarg = argv[optind+1];
			optind += 2;
		} else {
			optind++;
			optarg = 0;
		}

		goto done;
	}

	if ((*(arg+arglen) == '=') && (*(arg+arglen+1))) {
		optarg = arg+arglen+1;
	} else if (argv[optind+1] && argv[optind+1][0]) {
		optarg = argv[optind+1];
		optind += 2;
	} else {
		optind++;
		optopt = option->val;
		if (option->flag)
			*option->flag = option->val;
		return ':';
	}

done:
	if (option->flag) {
		*option->flag = option->val;
		return 0;
	}

	optind++;

	return option->val;
}

int getopt_long_only(int argc, char *argv[], const struct options *options,
		     int *lindex)
{
	int occurs = 0;
	int loptind;
	int i;
	unsigned int arglen;
	static int opt_moved = 0;
	char *arg;
	const struct options *option;

	if (optind >= argc - opt_moved)
		return -1;

	if (!argv[optind])
		return -1;

	arg = argv[optind];

	if (*arg == 0) {
		optind++;
		return getopt_long_only(argc, argv, options, lindex);
	}

	if (*arg != '-') {
		permute(argc, argv, optind);
		opt_moved++;
		return getopt_long_only(argc, argv, options, lindex);
	}

	if ((arg[0] == '-') && (arg[1] == '-'))
		arg += 2;
	else if (arg[0] == '-')
		arg += 1;

	for (arglen = 0; (arg[arglen] != '=') && arg[arglen]; ++arglen);

	option = 0;
	i = 0;
	while (options->name) {
		if (!getopt_strncmp(arg, options->name, arglen)) {
			occurs++;
			loptind = i;
			option = options;
		}
		options++;
		i++;
	}

	optarg = 0;
	if ((occurs <= 0) || (occurs > 1)) {
		optind++;
		optarg = arg;
		return '?';
	}

	if (lindex)
		*lindex = loptind;

	if (option->has_arg == no_argument) {
		optind++;
		goto done;
	}

	if (option->has_arg == optional_argument) {
		if ((*(arg+arglen) == '=') && (*(arg+arglen+1))) {
			optarg = arg+arglen+1;
		} else if (argv[optind+1] && argv[optind+1][0]) {
			optarg = argv[optind+1];
			optind += 2;
		} else {
			optind++;
			optarg = 0;
		}

		goto done;
	}

	if ((*(arg+arglen) == '=') && (*(arg+arglen+1))) {
		optarg = arg+arglen+1;
	} else if (argv[optind+1] && argv[optind+1][0]) {
		optarg = argv[optind+1];
		optind += 2;
	} else {
		optind++;
		optopt = option->val;
		if (option->flag)
			*option->flag = option->val;
		return ':';
	}

done:
	if (option->flag) {
		*option->flag = option->val;
		return 0;
	}

	optind++;

	return option->val;
}

int getopt(int argc, char *argv[], const char *optstring)
{
	static int opt_moved = 0;
	static int optpos = 0;
	char *opt;
	char *arg;

	if (!argv[optind])
		return -1;

	opt = &argv[optind][optpos];
	arg = argv[optind];

	if (optind >= argc - opt_moved)
		return -1;

	if (*opt == 0) {
		optind++;
		optpos = 0;
		return getopt(argc, argv, optstring);
	}

	/* Skip non-option argument */
	if (*arg != '-') {
		/* Move this argument to the end of argv */
		permute(argc, argv, optind);
		opt_moved++;
		optpos = 0;
		return getopt(argc, argv, optstring);
	}

	opt++;

	/* Check if *opt is a valid option. If it is, then break the loop.
	 * if its not, set optopt to *opt, increment the optpos counter
	 * and return '?'
	 */
	while (1) {
		if (*optstring == *opt) {
			break;
		} else if (*optstring == 0) {
			optopt = *opt;
			optpos++;
			return '?';
		}
		optstring++;
	}

	/* Check if this option does not takes a required argument. */
	if (*(optstring+1) != ':') {
		optpos++;
		return *opt;
	}

	/* If it takes a required argument, check if it is optional */
	if (*(optstring+2) == ':') {
		if (*(opt+1)) {
			optpos = 0;
			optind++;
			optarg = opt+1;
		} else if (argv[optind+1] && !(optind+1 >= argc - opt_moved)) {
			optarg = argv[optind+1];
			optind += 2;
			optpos = 0;
		} else {
			optind++;
			optpos = 0;
			optarg = 0;
		}

		return *opt;
	}

	/* If it is not optional */
	if (*(opt+1)) {
		optpos = 0;
		optind++;
		optarg = opt+1;
	} else {
		if ((!argv[optind+1]) || (!argv[optind+1][0]) ||
		    (optind+1 >= argc - opt_moved)) {
			optarg = 0;
			optopt = *opt;
			optind++;
			optpos = 0;
			return ':';
		}

		optarg = argv[optind+1];
		/* Skips this option's parameter */
		optind += 2;
		optpos = 0;
		return *opt;
	}

	return *opt;
}

#endif /* GETOPT_IMPLEMENTATION */

#endif /* GETOPT_H */
