PROJECT  ?= engine
PACKAGE  := ../design/$(PROJECT)/application_register_package.sv
CXXFLAGS := -std=c++20 -O2 -Wall -Wextra -Wpedantic -Wconversion -Werror

_build/application: $(PROJECT)/application.cpp driver.cpp driver.hpp _build/application_registers.hpp
	$(CXX) $(CXXFLAGS) -I. -I_build -o $@ $(PROJECT)/application.cpp driver.cpp

_build/application_registers.hpp: $(PACKAGE) generate_registers.awk
	mkdir -p _build
	awk -f generate_registers.awk $(PACKAGE) > $@
