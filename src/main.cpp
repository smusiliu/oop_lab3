#include <iostream>
#include "Application.h"

int main() {
	Application application(std::cin, std::cout);
	return application.run();
}
