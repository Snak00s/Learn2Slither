#ifndef ERROR_HPP
# define ERROR_HPP

#include <exception>
#include <iostream>

class Error
{
	public:
	class CreationError : public std::exception
	{
	protected:
		std::string _error;
	public:
		CreationError(std::string name) { this->_error = "Error : CreationError : \'" + name + "\'."; };
		~CreationError() = default;
		virtual const char *what() const throw() { return (this->_error.c_str()); }
	};

	class NotFoundedError : public std::exception
	{
	protected:
		std::string _error;
	public:
		NotFoundedError(std::string name) { this->_error = "Error : NotFoundedError : \'" + name + "\'."; };
		~NotFoundedError() = default;
		virtual const char *what() const throw() { return (this->_error.c_str()); }
	};
};


#endif