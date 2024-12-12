#include "ArgParser.h"
#include <stdio.h>

ArgParser::ArgParser(const string& programName)
: programName(programName),
	argc(0),
	argv(nullptr)
{ }

void ArgParser::parse(int argc, char** argv)
{
	this->argc = argc;
	this->argv = argv;

	if (argc < 2) {
		this->help();
		exit(1);
	}

	for (int i = 1; i < argc; ++i) {
		string argName = argv[i];

		if (!this->has(argName)) {
			fprintf(stderr, "Error: Unknown argument `%s`\n", argName.c_str());
			this->help();
			exit(1);
		}

		if (argName == "-h" || argName == "--help") {
			this->help();
			exit(0);
		}

		const Arg* argPtr = nullptr;
		string name = "";
		for (const auto& arg: this->args) {
			if (arg.shortName == argName || arg.longName == argName) {
				argPtr = &arg;
				name = arg.longName.empty() ? arg.shortName : arg.longName;
				break;
			}
		}

		if (argPtr->hasValue) {
			if (i + 1 >= argc) {
				fprintf(stderr, "Error: Missing value for argument `%s`\n", name.c_str());
				exit(1);
			}
			this->parsedValues[name] = argv[++i];
		}
		else
			this->parsedValues[name] = "true";
	}

	for (const Arg& arg : this->args) {
		if (!arg.required) continue;

		string name = arg.longName.empty() ? arg.shortName : arg.longName;
		if (parsedValues[name].empty() && arg.value.empty()) {
			fprintf(stderr, "Error: Missing required argument `%s`\n", name.c_str());
			exit(1);
		}
	}
}

void ArgParser::add(const Arg& arg) {
	this->args.push_back(arg);

	if (!arg.shortName.empty())
		this->parsedValues[arg.shortName] = arg.value;

	if (!arg.longName.empty())
		this->parsedValues[arg.longName] = arg.value;
}

string ArgParser::get(const string& name) const {
	auto it = this->parsedValues.find(name);
	if (it != this->parsedValues.end()) return it->second;

	fprintf(stderr, "Error: Argument %s not found\n", name.c_str());
	exit(1);
}

bool ArgParser::has(const string& name) const {
	return this->parsedValues.find(name) != this->parsedValues.end();
}

void ArgParser::help() const {
	printf("%s\n", this->programName.c_str());
	printf("Usage: %s [options]\n", this->argv[0]);
	printf("Options:\n");
	
	for (const Arg& arg : this->args) {
		printf("  %s, %s\t%s\n", arg.shortName.c_str(), arg.longName.c_str(), arg.description.c_str());
	}
}
