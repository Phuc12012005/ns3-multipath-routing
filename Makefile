# Build only. Run ./simulation separately for each experiment.
NS3_BUILD ?= $(HOME)/ns3/ns-3-dev/build
MODULES := applications flow-monitor point-to-point internet traffic-control bridge network stats core
NS3_LIBS := $(foreach module,$(MODULES),$(NS3_BUILD)/lib/libns3.45-$(module)-default.so)
NS3_FLAGS := -DNS3_BUILD_PROFILE_DEBUG -DNS3_ASSERT_ENABLE -DNS3_LOG_ENABLE

simulation: scratch/multipath-routing.cc $(wildcard scratch/multipath/*.h) Makefile $(NS3_LIBS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++20 -O2 $(NS3_FLAGS) -I"$(NS3_BUILD)/include" \
	    "$<" $(LDFLAGS) -Wl,-rpath,"$(NS3_BUILD)/lib" $(NS3_LIBS) $(LDLIBS) -o "$@"
