// Retrieves airport QNH for altitude correction; no weather UI or route lookup is provided.
#include "services/airport_pressure.h"
#include "services/pressure_root_ca.h"
#include "services/united_hubs.h"
#include <Arduino.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include <ctime>
#include <atomic>
namespace services::pressure {
namespace {
// The network task writes these values while the position parser reads them.
std::atomic<float> pressures[hubs::kHubCount];
std::atomic<uint32_t> observations[hubs::kHubCount];
uint32_t last_attempt=0,last_success=0;
}
// Reject stale observations; qnh() supplies standard pressure until a valid report exists.
bool hasRecentPressure(uint8_t hub){
 if(hub>=hubs::kHubCount)return false;
 const auto observation=observations[hub].load();const auto now=time(nullptr);
 return observation && now>=observation-120 && now-observation<3*3600 && pressures[hub].load()>=870;
}
float qnh(uint8_t hub){return hasRecentPressure(hub)?pressures[hub].load():1013.25f;}
void refresh(){
 // Wait for network time before TLS, retry failures after one minute, refresh successes after thirty.
 const uint32_t now=millis();
 if(time(nullptr)<1700000000 || (last_attempt && now-last_attempt<60000)
    || (last_success && now-last_success<1800000))return;
 last_attempt=now;
 WiFiClientSecure client;client.setCACert(kPressureRootCa);client.setHandshakeTimeout(8);
 HTTPClient http;http.useHTTP10(true);http.setConnectTimeout(4000);http.setTimeout(6000);
 String url="https://aviationweather.gov/api/data/metar?ids=";
 for(unsigned hub=0;hub<hubs::kHubCount;++hub){if(hub)url+=",";url+=hubs::icao(hub);}
 url+="&format=json";
 if(!http.begin(client,url))return;
 http.setUserAgent("AirlineRadar/1.0");
 const int code=http.GET();
 if(code!=200){Serial.printf("Airport pressure: HTTP %d; standard pressure where unavailable\n",code);http.end();client.stop();return;}
 // Parse only station, pressure and observation time directly from the stream to limit RAM.
 JsonDocument filter;filter[0]["icaoId"]=true;filter[0]["altim"]=true;filter[0]["obsTime"]=true;
 JsonDocument doc;
 const auto error=deserializeJson(doc,http.getStream(),DeserializationOption::Filter(filter));
 http.end();client.stop();
 if(error){Serial.printf("Airport pressure: invalid response (%s)\n",error.c_str());return;}
 unsigned count=0;
 for(JsonObject record:doc.as<JsonArray>()){
  const char* id=record["icaoId"]|"";const float p=record["altim"]|0.0f;
  const uint32_t observation=record["obsTime"]|0u;
  if(p<870 || p>1085 || !observation)continue;
  for(unsigned hub=0;hub<hubs::kHubCount;++hub){
   if(strcmp(id,hubs::icao(hub))==0){
    pressures[hub].store(p);observations[hub].store(observation);++count;
   }
  }
 }
 if(count){last_success=now;Serial.printf("Airport pressure: refreshed %u airport pressure reports\n",count);}
}
}
