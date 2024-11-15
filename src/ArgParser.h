#pragma once

#include <map>
#include <string>
#include <vector>

using namespace std;

struct Arg {
	string shortName;
	string longName;
	string description;
	string value;
	bool required;
	bool hasValue;

	Arg(string shortName, string longName, string description, string value = "",
			bool required = false, bool hasValue = true)
	: shortName(shortName),
		longName(longName),
		description(description),
		value(value),
		required(required),
		hasValue(hasValue)
	{ }
};

class ArgParser
{
public:
	ArgParser(const string& programName = "");
	~ArgParser() = default;

	void parse(int argc, char** argv);
	void add(const Arg& arg);
	string get(const string& name) const;
	bool has(const string& name) const;
	void help() const;

private:
	int argc;
	char** argv;

	string programName;
	vector<Arg> args;
	map<string, string> parsedValues;
};
