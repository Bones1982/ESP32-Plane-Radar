#pragma once
#include <fstream>
#include <filesystem>
#include <cstdint>
#include <cstdio>
#include <cstring>
extern uint64_t test_ms;
inline uint32_t millis(){return test_ms;}
struct SerialMock{template<class...A>void printf(const char* f,A...a){std::printf(f,a...);}};
inline SerialMock Serial;
constexpr int FILE_READ=0,FILE_APPEND=1,FILE_WRITE=2;
struct File{
 std::fstream f;
 File()=default;
 explicit File(const char* p,int mode){
  auto flags=std::ios::binary | (mode==FILE_READ?std::ios::in:std::ios::out);
  if(mode==FILE_APPEND)flags|=std::ios::app;
  if(mode==FILE_WRITE)flags|=std::ios::trunc;
  f.open(std::string("work/trail-store-native-fixtures")+p,flags);
 }
 explicit operator bool()const{return f.is_open() && f.good();}
 size_t read(uint8_t* p,size_t n){f.read(reinterpret_cast<char*>(p),n);return f.gcount();}
 size_t write(const uint8_t* p,size_t n){f.write(reinterpret_cast<const char*>(p),n);return f.good()?n:0;}
 void close(){f.close();}
};
struct SpiffsMock{
 bool begin(bool){std::filesystem::create_directories("work/trail-store-native-fixtures");return true;}
 File open(const char* p,int mode){return File(p,mode);}
};
inline SpiffsMock SPIFFS;
