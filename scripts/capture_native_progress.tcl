# Read-only E350 + NDAT capture. No source write or hardware reset.
# Usage: quartus_stp -t this.tcl <cable> <ready-file> <duration-ms>
load_package insystem_source_probe
if {[llength $argv] != 3} { error "Expected cable, unused ready-file, duration-ms" }
lassign $argv hardware ready_file duration
if {![string is integer -strict $duration] || $duration < 1000 || $duration > 120000} {
    error "Duration must be 1000..120000 ms"
}
if {[file exists $ready_file]} { error "Ready marker already exists" }
set devices [get_device_names -hardware_name $hardware]
if {[llength $devices] != 1 || ![string match {*AGIB023R18*} [lindex $devices 0]]} {
    error "Expected exactly one IA-780i FPGA on the dedicated cable"
}
set device [lindex $devices 0]
array set indices {E350 {} NDAT {}}
foreach instance [get_insystem_source_probe_instance_info -hardware_name $hardware -device_name $device] {
    set name [lindex $instance 3]
    if {$name in {E350 NDAT} && [lindex $instance 1] == 1 && [lindex $instance 2] == 128} {
        lappend indices($name) [lindex $instance 0]
    }
}
foreach name {E350 NDAT} {
    if {[llength $indices($name)] != 1} { error "Expected one 128-bit $name diagnostic probe" }
}
start_insystem_source_probe -hardware_name $hardware -device_name $device
set started [clock milliseconds]
set ready 0
set result [catch {
    while {[clock milliseconds] - $started < $duration} {
        set boot [read_probe_data -instance_index $indices(E350) -value_in_hex]
        set boot_end [expr {[clock milliseconds] - $started}]
        set data_start [expr {[clock milliseconds] - $started}]
        set data [read_probe_data -instance_index $indices(NDAT) -value_in_hex]
        set data_end [expr {[clock milliseconds] - $started}]
        if {![regexp {^[0-9a-fA-F]{32}$} $boot] || ![string equal -nocase [string range $boot 0 3] "3251"]} {
            error "Invalid E350 tag or width"
        }
        if {![regexp {^[0-9a-fA-F]{32}$} $data] || ![string equal -nocase [string range $data 0 5] "4e4401"]} {
            error "Invalid NDAT tag, version or width"
        }
        puts "SNAPSHOT $boot_end $boot"
        puts "NDATA $data_start $data_end $data"
        flush stdout
        if {!$ready} {
            set marker [open $ready_file {WRONLY CREAT EXCL}]
            puts $marker "E350_AND_NDAT_CAPTURE_STARTED"
            close $marker
            set ready 1
        }
        after 10
    }
} message]
end_insystem_source_probe
if {$result} { error $message }
