###
### Makefile for Gerp Project
###
### Author:  Sharon Kuang (skuang01) and bryan li (bli20)

## 
## Build up your Makefile in a similar manner as for Zap. Feel free 
## to use that Makefile to guide you! Note, you do NOT need rules for
## FSTree.o and DirNode.o as those (pre-compiled) object files are 
## provided to you.
## 
## At the end, you can delete this comment!
## 

##
## Here is a special rule that removes all .o files besides the provided ones 
## (DirNode.o and FSTree.o), all temporary files (ending with ~), and 
## a.out produced by running unit_test. First, we find all .o files 
## that are not provided files, then we run rm -f on each found file 
## using the -exec find flag. Second, we delete the temporary files
## and a.out. @ is used to suppress stdout.
## 
## You do not need to modify or further comment this rule!
##

CXX = clang++
CXXFLAGS = -g3 -Wall -Wextra -Wpedantic -Wshadow -O2

# all: processing.o

# processing.o: processing.cpp processing.h FSTree.h DirNode.h
# 	$(CXX) $(CXXFLAGS) -c processing.cpp

# unit_test: unit_tests.h processing.o FSTree.o DirNode.o
# 	$(CXX) $(CXXFLAGS) -o unit_test processing.o FSTree.o DirNode.o

unit_test: unit_test_driver.o processing.o FSTree.o DirNode.o
	$(CXX) $(LDFLAGS) -o a.out unit_test_driver.o processing.o FSTree.o DirNode.o

unit_test_driver.o: unit_test_driver.cpp unit_tests.h processing.h DirNode.h FSTree.h
	$(CXX) $(CXXFLAGS) -c unit_test_driver.cpp

processing.o: processing.cpp processing.h FSTree.h DirNode.h
	$(CXX) $(CXXFLAGS) -c processing.cpp
clean:
	@find . -type f \( \
		-name '*.o' ! -name 'FSTree.o' ! -name 'DirNode.o' \
		\) -exec rm -f {} \;
	@rm -f *~ a.out

	

