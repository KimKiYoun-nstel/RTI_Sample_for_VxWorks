# Makefile - VxWorks 23.03 RTP + RTI Connext DDS 7.3.0 CTL (Modern C++)

# 사용 전제:
#   - WIND_BASE, WIND_CC_SYSROOT 은 wrenv -p vxworks-23.03 에서 이미 설정되어 있다고 가정
#   - NDDSHOME_CTL = CTL (VxWorks용) RTI Connext DDS 7.3.0 설치 경로
#
# 빌드 순서 (Windows CMD, wrenv 안에서):
#   > wrenv -p vxworks-23.03
#   > set NDDSHOME_CTL=D:\WindRiver\workspace\rti_connext_dds-7.3.0
#   > set WIND_CC_SYSROOT=D:\WindRiver\workspace\VxWorksProjects\t2080_VSB_SMP
#   > cd D:\WindRiver\workspace\dds_pubsub_vxworks
#   > make idl    (최초 1회)
#   > make        (hello_publisher.vxe, hello_subscriber.vxe 생성)

# --- RTI 경로 설정 ---

ifndef NDDSHOME_CTL
  $(error Please set NDDSHOME_CTL to your RTI Connext DDS CTL installation directory)
endif

# RTI VxWorks 라이브러리 디렉터리 (사용자가 제공한 경로 기반)
RTI_VX_LIB_DIR ?= $(NDDSHOME_CTL)/lib/ppce6500Vx23.03llvm15.0_rtp

ifeq ($(BUILD),Release)
  RTI_LIB_SUFFIX = z
  CXXFLAGS += -O2
else
  RTI_LIB_SUFFIX = zd
  CXXFLAGS += -g -O0
endif

# Modern C++ (cpp2) 사용 - 필요한 라이브러리만 명시적으로 링크
RTI_LIBS := \
    $(RTI_VX_LIB_DIR)/libnddscpp2$(RTI_LIB_SUFFIX).a \
    $(RTI_VX_LIB_DIR)/librticonnextmsgcpp2$(RTI_LIB_SUFFIX).a \
    $(RTI_VX_LIB_DIR)/libnddsc$(RTI_LIB_SUFFIX).a \
    $(RTI_VX_LIB_DIR)/libnddscore$(RTI_LIB_SUFFIX).a

# VxWorks 툴체인 (wrenv가 PATH에 넣어주는 wr-c++)
CXX = wr-c++

GEN_DIR := generated
SRC_DIR := src
LDFLAGS += -rtp -static
CXXFLAGS += -std=c++11 \
            -I$(NDDSHOME_CTL)/include \
            -I$(NDDSHOME_CTL)/include/ndds \
            -I$(NDDSHOME_CTL)/include/ndds/hpp \
            -I$(WIND_CC_SYSROOT)/usr/h \
            -I$(WIND_CC_SYSROOT)/usr/h/public \
            -I./generated \
            -DRTI_VXWORKS -DRTI_CLANG

# rtiddsgen -language C++11 -d generated hello_world.idl 로 생성되는 파일 이름 기준
GEN_SRC = \
    $(GEN_DIR)/hello_world.cxx \
    $(GEN_DIR)/hello_worldPlugin.cxx

PUB_SRC = $(SRC_DIR)/hello_publisher.cxx
SUB_SRC = $(SRC_DIR)/hello_subscriber.cxx
HELLO_SRC = $(SRC_DIR)/hello.cxx
LISTENER_PUB_SRC = $(SRC_DIR)/hello_publisher_listener.cxx
LISTENER_SUB_SRC = $(SRC_DIR)/hello_subscriber_listener.cxx

PUB_OBJS = $(GEN_SRC:.cxx=.o) $(PUB_SRC:.cxx=.o)
SUB_OBJS = $(GEN_SRC:.cxx=.o) $(SUB_SRC:.cxx=.o)
HELLO_OBJS = $(GEN_SRC:.cxx=.o) $(HELLO_SRC:.cxx=.o)
LISTENER_PUB_OBJS = $(GEN_SRC:.cxx=.o) $(LISTENER_PUB_SRC:.cxx=.o)
LISTENER_SUB_OBJS = $(GEN_SRC:.cxx=.o) $(LISTENER_SUB_SRC:.cxx=.o)

all: hello_publisher.vxe hello_subscriber.vxe hello.vxe \
     hello_publisher_listener.vxe hello_subscriber_listener.vxe

$(GEN_DIR)/%.o: $(GEN_DIR)/%.cxx
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(SRC_DIR)/%.o: $(SRC_DIR)/%.cxx
	$(CXX) $(CXXFLAGS) -c $< -o $@

hello_publisher.vxe: $(PUB_OBJS)
	$(CXX) $(LDFLAGS) -o $@ $(PUB_OBJS) $(RTI_LIBS)

hello_subscriber.vxe: $(SUB_OBJS)
	$(CXX) $(LDFLAGS) -o $@ $(SUB_OBJS) $(RTI_LIBS)

hello.vxe: $(HELLO_OBJS)
	$(CXX) $(LDFLAGS) -o $@ $(HELLO_OBJS) $(RTI_LIBS)

hello_publisher_listener.vxe: $(LISTENER_PUB_OBJS)
	$(CXX) $(LDFLAGS) -o $@ $(LISTENER_PUB_OBJS) $(RTI_LIBS)

hello_subscriber_listener.vxe: $(LISTENER_SUB_OBJS)
	$(CXX) $(LDFLAGS) -o $@ $(LISTENER_SUB_OBJS) $(RTI_LIBS)
  
# 최초 1회: IDL -> 타입 코드 생성
idl:
	"$(NDDSHOME_CTL)/bin/rtiddsgen.bat" -language C++11 -d $(GEN_DIR) hello_world.idl

clean:
	- rm -f $(GEN_DIR)/* $(SRC_DIR)/*.o *.vxe

.PHONY: all idl clean
