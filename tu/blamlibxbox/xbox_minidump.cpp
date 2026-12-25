// blamlibxbox/xbox_minidump.obj: from the records 0x21a4b8
// @compiler xdk6130
// @flags /TP /O1 /Oc

#include "tag_files/files.h"
#include "main/main_crash_report.h"
#include "tag_files/file_reference.h"

// @address 0x22b000 upload_minidump_start
extern "C" bool upload_minidump_start(long maximum_file_count, s_file_reference *out_file_list)
{
    c_crash_report_output_path crash_report_path;

    crash_report_path.m_path.print("%s%s%s", crash_report_path.m_root.get_string(), crash_report_path.m_crash_folder_name.get_string(),
        "minidump.sdmp");
    file_reference_create_from_path(out_file_list, crash_report_path.m_path.get_string(), false);
    return true;
}
