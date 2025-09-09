###############################################################
#
#File:
#	pitch_correction Makefile
#Program:
#	pitch_correction's Makefile
#    exe命名规则:
#    debug  xxxD
#    release xxx
#History:
#	2017-01-06 allenyang creat
###############################################################

###  OS and shell ### 
TrunkDir		:= ../

SHELL		:= /bin/bash
OS_NAME		:= $(shell uname -s)

AR		:= ar
SED		:= sed
AWK		:= awk
MV		:= mv
RM		:= rm -f
ECHO		:= echo


DEBUG_OPTION=YES

# 编译选项
CC      := gcc
ifeq ($(DEBUG_OPTION),YES)
# CFLAGS      := -g -pg -ggdb -fPIC -D DEBUG 
CFLAGS      := -g -ggdb -fPIC -D DEBUG 
else
CFLAGS      :=  -fPIC
endif

CXX     := g++
ifeq ($(DEBUG_OPTION),YES)
# CXXFLAGS    := -pg -g -ggdb -std=c++11 -fPIC  -Wall -Wno-sign-compare -Wno-unused-local-typedefs    -Wno-deprecated-declarations -Winit-self  -D __NON_ACCELERATE__ -DKALDI_DOUBLEPRECISION=0 -D DEBUG
CXXFLAGS    := -g -ggdb -std=c++11 -fPIC  -Wall -Wno-sign-compare -Wno-unused-local-typedefs    -Wno-deprecated-declarations -Winit-self  -D __NON_ACCELERATE__ -DKALDI_DOUBLEPRECISION=0 -D DEBUG
else
CXXFLAGS    := -msse -msse2 -std=c++11 -fPIC -Wall -Wno-sign-compare -Wno-unused-local-typedefs    -Wno-deprecated-declarations -Winit-self   -D __NON_ACCELERATE__ -DKALDI_DOUBLEPRECISION=0
endif

#链接选项
LDFDIRS		:= -L$(TrunkDir)

#ifeq ($(DEBUG_OPTION),YES)
LIBS	:=  -lm -ldl -lpthread
#LIBS	:= -Wl,-lm rdynamic -lpthread -lswresample -lavcodec  -lavfilter -lavutil -lpostproc -lswscale -ldl 
#else
#LIBS	:= -Wl,--no-as-needed -lpthread -lswresample -lavcodec  -lavfilter -lavutil -lpostproc -lswscale -ldl
#endif

###  指定编译源码的头文件搜索路径 ### 
INCLUDE		:=	-I$(TrunkDir)src/ \
				-I$(TrunkDir)build/ \

APPOUTPUT	:=./bin/

### sourcefile search dir,sourcefile suffix,objdir,srcdirs###
SFIX_CC	:= .cc
SFIX_CPP	:= .cpp
SFIX_C		:= .c

ifeq ($(DEBUG_OPTION),YES)
OBJDIR		:= ./obj_d
else
OBJDIR		:= ./obj
endif

#指定源文件的搜索路径，如果有多个目录，顺序往后加即可，目录不可重复，否则会出现重复符号定义
SRCDIRS		:= 	$(TrunkDir)src/ \
				$(TrunkDir)build

VPATH		:= $(SRCDIRS)

# source file names set, obj names set
#通过指定固定目录去搜索源文件，比较方便指定源文件目录
#如果文件的目录层数比较多，可以直接用find目录来递归查找所有源文件
CCSRCS	:= $(notdir $(foreach x,$(SRCDIRS),$(wildcard $(addprefix $(x)/*,$(SFIX_CC)))))
CCOBJS	:= $(patsubst %$(SFIX_CC),$(OBJDIR)/%.o,$(notdir $(CCSRCS)))

#CPPSRCS	:= $(shell find ../AutoRap/ -name *$(SFIX_CPP))
CPPSRCS	:= $(notdir $(foreach x,$(SRCDIRS),$(wildcard $(addprefix $(x)/*,$(SFIX_CPP)))))
CPPOBJS	:= $(patsubst %$(SFIX_CPP),$(OBJDIR)/%.o,$(notdir $(CPPSRCS)))

#CSRCS		:= $(shell find ../pitch_correction/ -name *$(SFIX_C))
CSRCS	:= $(notdir $(foreach x,$(SRCDIRS),$(wildcard $(addprefix $(x)/*,$(SFIX_C)))))
COBJS	:= $(patsubst %$(SFIX_C),$(OBJDIR)/%.o,$(notdir $(CSRCS)))


# program name
ifeq ($(DEBUG_OPTION),YES)
PROGRAM	:= pitch_correctionD
else
PROGRAM	:= pitch_correction
endif

# dependency ,compile link rule
.PHONY: all check clean install
all:exe
exe:$(CPPOBJS) $(COBJS) $(CCOBJS)
	@mkdir -p $(APPOUTPUT)
	# $(CXX) -o $(APPOUTPUT)/$(PROGRAM) -pg $(CPPOBJS) $(COBJS) $(CCOBJS) $(LDDIRS) $(LIBS)
	$(CXX) -o $(APPOUTPUT)/$(PROGRAM) $(CPPOBJS) $(COBJS) $(CCOBJS) $(LDDIRS) $(LIBS)

$(OBJDIR)/%.o: %.cpp
	@mkdir -p $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@ $(INCLUDE)
$(OBJDIR)/%.o: %.cc
	@mkdir -p $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@ $(INCLUDE)
$(OBJDIR)/%.o: %.c
	@mkdir -p $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@ $(INCLUDE) 
clean:
	$(RM) $(CPPOBJS)
	$(RM) $(CCOBJS)
	$(RM) $(COBJS)
	$(RM) $(SOOUTPUT)/lib$(PROGRAM)
check:
	@$(ECHO) OS_NAME : $(OS_NAME)
	@$(ECHO) SRCDIRS : $(SRCDIRS)
	@$(ECHO) CPPOBJS : $(CPPOBJS)
	@$(ECHO) CPPSRCS : $(CPPSRCS)
	@$(ECHO) COBJS : $(COBJS)
	@$(ECHO) CSRCS : $(CSRCS)
	@$(ECHO) CCOBJS : $(CCOBJS)
	@$(ECHO) CCSRCS : $(CCSRCS)
	@$(ECHO) VPATH   : $(VPATH)
	@$(ECHO) CFLAGS   : $(CFLAGS)
	@$(ECHO) CXXFLAGS   : $(CXXFLAGS)
	@$(ECHO) LDDIRS   : $(LDDIRS)
	@$(ECHO) LIBS   : $(LIBS)
	@$(ECHO) INCLUDE : $(INCLUDE)
