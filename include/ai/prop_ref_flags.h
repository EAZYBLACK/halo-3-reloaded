#ifndef AI_PROP_REF_FLAGS_H
#define AI_PROP_REF_FLAGS_H
// Dialogue flag at bit 1; perception also names bit 0 salient.
enum e_prop_ref_flags {
    _prop_ref_valid_target_bit = 0,
    _prop_ref_flag_salient = 0,
    _prop_ref_process_event_bit = 1,
    _prop_ref_salience_dirty_bit = 3,
    _prop_ref_unboardable_bit = 4
};
#endif
