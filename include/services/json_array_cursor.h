// Locates streamed aircraft-array records for bounded JSON parsing.
#pragma once
#include <cstddef>
#include <cstring>
namespace services::json {
// Single-byte lookahead permits ArduinoJson to parse one object at a time.
template<class Source> class Cursor {
 public:
  explicit Cursor(Source& s): source_(s) {}
  int peek() { if (next_ == -2) next_=source_.read(); return next_; }
  int read() { int c=peek(); next_=-2; return c; }
  size_t readBytes(char* out,size_t n) { size_t i=0; for(;i<n;++i) {int c=read();if(c<0)break;out[i]=static_cast<char>(c);}return i; }
  int skipWhitespace() { while(peek()==' '||peek()=='\n'||peek()=='\r'||peek()=='\t')read();return peek(); }
  bool string(char* out,size_t capacity) {
    if(read()!='"')return false;
    size_t n=0;int c;
    while((c=read())>=0) {
      if(c=='"') {if(capacity)out[n]='\0';return true;}
      if(c=='\\') {c=read();if(c<0)return false;}
      if(capacity && n+1<capacity)out[n++]=static_cast<char>(c);
    }
    return false;
  }
  bool skipValue() {
    int c=skipWhitespace();
    if(c=='"')return string(nullptr,0);
    if(c=='{'||c=='[') {
      char closing[32];size_t depth=0;
      do {
        c=peek();if(c<0)return false;
        if(c=='"') {if(!string(nullptr,0))return false;continue;}
        read();
        if(c=='{'||c=='[') {if(depth==32)return false;closing[depth++]=c=='{'?'}':']';}
        else if(c=='}'||c==']') {if(!depth||closing[--depth]!=c)return false;}
      } while(depth);
      return true;
    }
    bool any=false;
    while((c=peek())>=0 && c!=',' && c!='}' && c!=']' && c!=' ' && c!='\n' && c!='\r' && c!='\t') {read();any=true;}
    return any;
  }
  bool seekArray(const char* name) {
    if(skipWhitespace()!='{'||read()!='{')return false;
    for(;;) {
      if(skipWhitespace()!='"')return false;
      char key[32];if(!string(key,sizeof(key)))return false;
      if(skipWhitespace()!=':'||read()!=':')return false;
      if(std::strcmp(key,name)==0) return skipWhitespace()=='[' && read()=='[';
      if(!skipValue())return false;
      if(skipWhitespace()!=','||read()!=',')return false;
    }
  }
 private:
  Source& source_;int next_=-2;
};
}
