#pragma once
#include <cmath>
#include <algorithm>
namespace liberty::pitch {
enum class Register {Unknown,Low,Middle,High};
class RegisterTracker {
 float average=0;int count=0;Register current=Register::Unknown;
public:
 void reset(){average=0;count=0;current=Register::Unknown;}
 Register update(float hz,float confidence) noexcept{if(hz<65||hz>1000||confidence<.82f){if(++count>=20)reset();return current;}count=0;average=average>0?.95f*average+.05f*hz:hz;
 if(current==Register::Low&&average<165)return current;if(current==Register::High&&average>290)return current;current=average<145?Register::Low:average>315?Register::High:Register::Middle;return current;}
 float centerHz()const noexcept{return average;}
};
}