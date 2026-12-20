#include "engine/CriticalSectionWrapper.cpp"
#include "DirectSoundResourceLifetime.cpp"
#include "audio/BgmHandleResult.hpp"
#include "assets/ResourceHandleManager.hpp"
#include "engine/CriticalSectionWrapper.hpp"
#include <string>
#include <vector>
#include <list>
#include <new>
// Make the real reader cleanup visible to the lifetime comparison TUs.
#define TH105_FILE_READER_OWNER_DTOR_VISIBLE
#include "audio/BgmStreamLifetime.cpp"
#undef TH105_FILE_READER_OWNER_DTOR_VISIBLE
namespace th105 {
static const Guid bgm_buffer_iid={0x6825a449,0x7524,0x4d82,{0x92,0x0f,0x50,0xe3,0x6a,0xb3,0xab,0x1e}};
extern "C" const char create_sound_buffer_error[];
extern "C" const char direct_sound_error_title[];
HResult __stdcall create_secondary_buffer8(const DirectSoundBufferDescription *description,DirectSoundBuffer8 **buffer)
{
 DirectSoundBuffer *temporary=0;
 HResult result=g_direct_sound_globals.direct_sound->create_sound_buffer(description,&temporary,0);
 if(result<0) {MessageBoxA(0,create_sound_buffer_error,direct_sound_error_title,0);return result;}
 result=temporary->query_interface(&bgm_buffer_iid,reinterpret_cast<void **>(buffer));
 temporary->release();
 return result;
}
struct BgmAllocationLock {
 CriticalSectionWrapper *lock;
 BgmAllocationLock(CriticalSectionWrapper *p):lock(p){EnterCriticalSection(&lock->critical_section_04);}
 ~BgmAllocationLock(){LeaveCriticalSection(&lock->critical_section_04);}
};
struct BgmAllocationManager50 {
 BgmAllocationManager50();
 virtual ~BgmAllocationManager50();
 std::vector<BgmStreamRuntime *> streams;
 std::vector<unsigned> generations;
 std::list<unsigned> free;
 unsigned generation_30;
 CriticalSectionWrapper lock_34;
 BgmStreamRuntime *acquire(BgmHandleResult &result);
 BgmStreamRuntime *lookup(int handle);
 void release(unsigned handle);
};
typedef char ManagerSize[sizeof(BgmAllocationManager50)==0x50?1:-1];
BgmStreamRuntime *BgmAllocationManager50::acquire(BgmHandleResult &result)
{
 BgmAllocationLock lock(&lock_34);
 ResourceHandleToken &token=*reinterpret_cast<ResourceHandleToken *>(&result.value);
 unsigned slot;
 if(free.empty()) {
  slot=streams.size();
  if(++generation_30>0xffff)generation_30=1;
  token.slot_00=static_cast<unsigned short>(slot);
  token.generation_02=static_cast<unsigned short>(generation_30);
  streams.push_back(new BgmStreamRuntime);
  generations.push_back(token.generation_02);
 } else {
  slot=free.back();
  if(++generation_30>0xffff)generation_30=1;
  token.slot_00=static_cast<unsigned short>(slot);
  token.generation_02=static_cast<unsigned short>(generation_30);
  free.pop_back();
  const unsigned generation=token.generation_02;
  generations[slot]=generation;
  BgmStreamRuntime *stream=streams.at(slot);
  if(stream)new (stream) BgmStreamRuntime;
 }
 return streams.at(slot);
}
}

namespace th105 {
struct BgmAllocationServiceView {
 unsigned char prefix_00[0x38];
 BgmAllocationManager50 manager;
 BgmHandleResult allocate_handle();
};
BgmHandleResult BgmAllocationServiceView::allocate_handle()
{
 BgmHandleResult result;
 manager.acquire(result);
 return result;
}
}

namespace th105 {
BgmStreamRuntime *BgmAllocationManager50::lookup(int handle) {
 BgmAllocationLock guard(&lock_34);
 const ResourceHandleToken &token=*reinterpret_cast<const ResourceHandleToken *>(&handle);
 unsigned short slot=token.slot_00;
 if(generations.size()<=slot || generations[slot]!=token.generation_02)return 0;
 return streams.at(slot);
}
}

namespace th105 {
void BgmAllocationManager50::release(unsigned handle)
{
 EnterCriticalSection(&lock_34.critical_section_04);
 __declspec(align(8)) ResourceHandleToken token;
 memcpy(&token, &handle, sizeof(token));
 unsigned short slot=token.slot_00;
 if(generations[slot]==token.generation_02){
  generations[slot]=0;
  streams.at(slot)->~BgmStreamRuntime();
  free.push_back(slot);
 }
 LeaveCriticalSection(&lock_34.critical_section_04);
}
}

namespace th105 {
BgmAllocationManager50::~BgmAllocationManager50()
{
    for (unsigned index = 0; index < streams.size(); ++index)
        delete streams[index];
}
}

namespace th105 {
BgmAllocationManager50::BgmAllocationManager50()
{
 generation_30 = 0;
}
}
