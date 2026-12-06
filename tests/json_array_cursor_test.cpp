#include "services/json_array_cursor.h"
#include <ArduinoJson.h>
#include <cassert>
#include <string>
struct Source { std::string text; size_t pos=0; int read(){return pos<text.size()?static_cast<unsigned char>(text[pos++]):-1;} };
int main(){
 Source source;source.text=R"({"metadata":{"text":"ac","array":[1,{"x":"\\\""}]},"count":200,"ac":[)";
 for(int i=0;i<200;++i){if(i)source.text+=",";source.text+="{\"flight\":\"UAL123\",\"lat\":41.2,\"discard\":[1,2,3]}";}
 source.text+="] ,\"msg\":\"ok\"}";
 services::json::Cursor<Source> cursor(source);assert(cursor.seekArray("ac"));
 JsonDocument filter;filter["flight"]=true;filter["lat"]=true;
 JsonDocument doc;int count=0;
 for(;;){assert(cursor.skipWhitespace()=='{');auto err=deserializeJson(doc,cursor,DeserializationOption::Filter(filter));assert(!err);assert(doc["flight"]=="UAL123");assert(doc["discard"].isNull());++count;doc.clear();int sep=cursor.skipWhitespace();cursor.read();if(sep==']')break;assert(sep==',');}
 assert(count==200);
 Source empty;empty.text="{\"ac\": []}";services::json::Cursor<Source> ec(empty);assert(ec.seekArray("ac"));assert(ec.skipWhitespace()==']');
 Source missing;missing.text="{\"x\":\"ac\"}";services::json::Cursor<Source> mc(missing);assert(!mc.seekArray("ac"));
 Source broken;broken.text="{\"ac\":[{\"flight\":\"UAL";services::json::Cursor<Source> bc(broken);assert(bc.seekArray("ac"));assert(deserializeJson(doc,bc));
}
