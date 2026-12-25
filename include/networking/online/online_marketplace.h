#ifndef NETWORKING_ONLINE_MARKETPLACE_H
#define NETWORKING_ONLINE_MARKETPLACE_H

#include "cseries/async_xoverlapped_types.h"
#include "cseries/crt_xdk.h"
#include "shell/shell.h"
#include "saved_games/marketplace_asset_types.h"
#include "tag_files/file_last_modification_date.h"

// XEnumerate reply layout from the XDK's xonline.h (XMARKETPLACE_ASSET_PACKAGE / XMARKETPLACE_ASSET_ENUMERATE_REPLY).
// Skipped when the real <xonline.h> is already included (via xtl.h): same layout, XDK member names.
#ifndef __XONLINE__
struct XMARKETPLACE_ASSET_PACKAGE {
    s_file_last_modification_date enumerate_time;
    unsigned long asset_count;
    unsigned long total_asset_count;
    s_marketplace_asset assets[1];
};
struct XMARKETPLACE_ASSET_ENUMERATE_REPLY {
    unsigned char signature[256];
    XMARKETPLACE_ASSET_PACKAGE asset_package;
};
#endif
class c_online_marketplace_enumerate_assets_task : public c_overlapped_task {
public:
    c_online_marketplace_enumerate_assets_task()
        : c_overlapped_task(0, 0),
          m_controller_index(k_no_controller),
          m_enumeration_handle((void *)-1),
          m_overlapped_results_buffer(0),
          m_result_count(0)
    {
    }
    virtual ~c_online_marketplace_enumerate_assets_task();
    static __forceinline void operator delete(void *block)
    {
        if (block != 0)
            RtlFreeHeap(GetProcessHeap(), 0, block);
    }
    virtual void reset();
    virtual const char *get_context_string() const;
    virtual unsigned long start(void *platform_handle);
    virtual void success(unsigned long return_result);
    virtual void complete();
    virtual bool is_result_successful(unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error);
    e_controller_index m_controller_index;
    void *m_enumeration_handle;
    XMARKETPLACE_ASSET_ENUMERATE_REPLY *m_overlapped_results_buffer;
    s_marketplace_asset m_results[32];
    long m_result_count;
};

#ifndef __XONLINE__
// XDK asset declaration for task users that do not include xonline.h.
typedef struct _XMARKETPLACE_ASSET
{
    unsigned long dwAssetID;
    unsigned long dwQuantity;
} XMARKETPLACE_ASSET;
#endif

// The two tasks below use different packing, so each keeps its own layout.
#pragma pack(push, 4)
class c_online_marketplace_consume_asset_task : public c_overlapped_task
{
public:
    c_online_marketplace_consume_asset_task()
        : c_overlapped_task(0, 0),
          m_controller_index(k_no_controller),
          m_asset()
    {
    }
    virtual const char *get_context_string() const;
    virtual unsigned long start(void *platform_handle);
    e_controller_index m_controller_index;
    XMARKETPLACE_ASSET m_asset;
};
#pragma pack(pop)

#pragma pack(push, 8)
class c_online_marketplace_purchase_task : public c_overlapped_task
{
public:
    // A new task has no controller or offer and reports E_FAIL until started.
    c_online_marketplace_purchase_task()
        : c_overlapped_task(0, 0),
          m_controller_index(k_no_controller),
          m_offer_id(0),
          m_purchase_result((long)0x80004005L)
    {
    }
    virtual const char *get_context_string() const;
    virtual unsigned long start(void *platform_handle);
    __forceinline void initialize(e_controller_index controller_index, unsigned __int64 offer_id)
    {
        m_controller_index = controller_index;
        m_offer_id = offer_id;
        m_purchase_result = (long)0x80004005L;
    }

    e_controller_index m_controller_index;
    unsigned __int64 m_offer_id;
    long m_purchase_result;
};
#pragma pack(pop)

#endif // NETWORKING_ONLINE_MARKETPLACE_H
