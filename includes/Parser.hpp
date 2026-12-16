#include"main.hpp"

enum class ParseResult {
	END,
	HELP
};

class Parser
{
	private:
		std::unordered_map<std::string, std::vector<std::string> >	_data;
		std::unordered_map<std::string, std::string>				_types;
		std::unordered_map<std::string, bool>						_argfounded;
		std::string													_help;
		enum class TYPE { INT, DOUBLE, STRING };
	public:
		Parser(void);
		~Parser();

		void														addArgToParse(std::string argname, std::string type);
		ParseResult													parse(char **argv, int argc);

		std::unordered_map<std::string, std::vector<std::string> > const	&getParsedData(void) const;
		std::unordered_map<std::string, bool> const							&getDataFounded(void) const;

		void																setHelpMessage(std::string const help_message);

		class TypeMissmatchException : public std::exception
		{
			protected:
				std::string _error;
			public:
				TypeMissmatchException(std::string arg, std::string expectedType, std::string word)
				{
					this->_error = "Error : TypeMissmatchException - \'" + word + "\' - type \'" + expectedType + "\' expected for \'" + arg + "\'.";
				};
				~TypeMissmatchException() = default;
				virtual const char *what() const throw()
				{
					return (this->_error.c_str());
				}
		};

		class TypeErrorException : public std::exception
		{
			protected:
				std::string _error;
			public:
				TypeErrorException(std::string type)
				{
					this->_error = "Error : TypeErrorException - \'" + type + "\' - incorrect, accepted type are 'int', 'double/float' and 'string'.";
				};
				~TypeErrorException() = default;
				virtual const char *what() const throw()
				{
					return (this->_error.c_str());
				}
		};
};