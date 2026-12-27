// interfacelibxbox/chud_globals_definitions.obj: from the records 0x186b80
// @flags /TP /O2
#include "cseries/cseries.h"
#include "interface/chud/chud.h"
#include "tag_files/tag_types.h"

struct s_chud_skin_color_table {
  long row_count;
  TAG_POINTER(long) values;                    // 130 per row, the first unused
};

// The table's value at (row, column), both clamped (0 when the table is empty). The clamps are
// MIN(MAX(...)) macros evaluate the clamp operands twice; the first parameter is unused.
// @address 0x196bf8 ?chud_globals_definition_get_skin_color@@YAKPBUs_chud_globals_definition@@JJ@Z
unsigned long chud_globals_definition_get_skin_color(const s_chud_globals_definition *definition, long skin_index, long color_index)
{
  // match: 0x196bf8: taking the parameter address preserves its home stack store.
  const s_chud_globals_definition * const *unused_address = &definition;
  (void)unused_address;
  s_chud_skin_color_table *table = ((s_chud_skin_color_table *)chud_globals);
  long result = 0;
  skin_index = MIN(MAX(skin_index, 0), table->row_count - 1);
  color_index = MIN(MAX(color_index, 0), 27);
  if (table->row_count > 0)
    result = table->values[skin_index * 130 + color_index + 1];
  return (unsigned long)result;
}
