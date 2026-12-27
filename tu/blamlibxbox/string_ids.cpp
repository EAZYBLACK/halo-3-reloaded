// blamlibxbox/string_ids.obj: from the records 0x2fe5d8
// @flags /TP /O1 /Oc
#include "tag_files/string_ids.h"
long string_id_number(long index) {
    long result = 0;
    long number_string_ids[101] = {
        _string_id_global__0, _string_id_global__1, _string_id_global__2, _string_id_global__3, _string_id_global__4,
        _string_id_global__5, _string_id_global__6, _string_id_global__7, _string_id_global__8, _string_id_global__9,
        _string_id_global__10, _string_id_global__11, _string_id_global__12, _string_id_global__13, _string_id_global__14,
        _string_id_global__15, _string_id_global__16, _string_id_global__17, _string_id_global__18, _string_id_global__19,
        _string_id_global__20, _string_id_global__21, _string_id_global__22, _string_id_global__23, _string_id_global__24,
        _string_id_global__25, _string_id_global__26, _string_id_global__27, _string_id_global__28, _string_id_global__29,
        _string_id_global__30, _string_id_global__31, _string_id_global__32, _string_id_global__33, _string_id_global__34,
        _string_id_global__35, _string_id_global__36, _string_id_global__37, _string_id_global__38, _string_id_global__39,
        _string_id_global__40, _string_id_global__41, _string_id_global__42, _string_id_global__43, _string_id_global__44,
        _string_id_global__45, _string_id_global__46, _string_id_global__47, _string_id_global__48, _string_id_global__49,
        _string_id_global__50, _string_id_global__51, _string_id_global__52, _string_id_global__53, _string_id_global__54,
        _string_id_global__55, _string_id_global__56, _string_id_global__57, _string_id_global__58, _string_id_global__59,
        _string_id_global__60, _string_id_global__61, _string_id_global__62, _string_id_global__63, _string_id_global__64,
        _string_id_global__65, _string_id_global__66, _string_id_global__67, _string_id_global__68, _string_id_global__69,
        _string_id_global__70, _string_id_global__71, _string_id_global__72, _string_id_global__73, _string_id_global__74,
        _string_id_global__75, _string_id_global__76, _string_id_global__77, _string_id_global__78, _string_id_global__79,
        _string_id_global__80, _string_id_global__81, _string_id_global__82, _string_id_global__83, _string_id_global__84,
        _string_id_global__85, _string_id_global__86, _string_id_global__87, _string_id_global__88, _string_id_global__89,
        _string_id_global__90, _string_id_global__91, _string_id_global__92, _string_id_global__93, _string_id_global__94,
        _string_id_global__95, _string_id_global__96, _string_id_global__97, _string_id_global__98, _string_id_global__99,
        _string_id_global__100,
    };
    if (index >= 0 && (unsigned long)index < 101) {
        result = number_string_ids[index];
    }
    return result;
}
