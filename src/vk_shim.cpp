// Parlote, Copyright (C) 2026 RahWo2. SPDX-License-Identifier: GPL-3.0-or-later
// Charge vulkan-1.dll à la demande : l'appli démarre même sur un PC sans pilote Vulkan.
#include <windows.h>
#include <vulkan/vulkan_core.h>
static HMODULE dll(){ static HMODULE m=LoadLibraryExW(L"vulkan-1.dll",nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32); return m; }
bool vulkan_present(){ return dll()!=nullptr; }
template<class F> static F prendre(const char* n){ return dll()?(F)(void*)GetProcAddress(dll(),n):nullptr; }
extern "C" {
VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vkGetInstanceProcAddr(VkInstance i,const char* n){ static auto f=prendre<PFN_vkGetInstanceProcAddr>("vkGetInstanceProcAddr"); return f?f(i,n):nullptr; }
VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vkGetDeviceProcAddr(VkDevice d,const char* n){ static auto f=prendre<PFN_vkGetDeviceProcAddr>("vkGetDeviceProcAddr"); return f?f(d,n):nullptr; }
VKAPI_ATTR void VKAPI_CALL vkCmdCopyBuffer(VkCommandBuffer c,VkBuffer s,VkBuffer d,uint32_t n,const VkBufferCopy* r){ static auto f=prendre<PFN_vkCmdCopyBuffer>("vkCmdCopyBuffer"); f(c,s,d,n,r); }
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceFeatures2(VkPhysicalDevice p,VkPhysicalDeviceFeatures2* o){ static auto f=prendre<PFN_vkGetPhysicalDeviceFeatures2>("vkGetPhysicalDeviceFeatures2"); f(p,o); }
}
