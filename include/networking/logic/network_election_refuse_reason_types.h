#ifndef NETWORKING_LOGIC_NETWORK_ELECTION_REFUSE_REASON_TYPES_H
#define NETWORKING_LOGIC_NETWORK_ELECTION_REFUSE_REASON_TYPES_H
// Why a peer refuses election participation (c_network_session::handle_election). Names are
// the March k_election_refuse_reason_strings table entries with '-' as '_'; entry 0 shares
// the join table's "no-reason-given". Every value below is stored under the same condition
// March stores it, so the values match March exactly.
enum e_network_election_refuse_reason
{
    _network_election_refuse_reason_none = 0,
    _network_election_refuse_reason_no_session,  // March entry 1 "no-session"; landed name kept
    _network_election_refuse_reason_not_established,  // March entry 2 "not-established"
    _network_election_refuse_reason_leaving,  // March entry 3 "leaving"
    _network_election_refuse_reason_still_connected,  // March entry 4 "still-connected"
    _network_election_refuse_reason_local_host,  // March entry 5 "local-host"
    _network_election_refuse_reason_alternate_host,  // March entry 6 "alternate-host"
    _network_election_refuse_reason_decision_corrupt,
    _network_election_refuse_reason_waiting_for_update,
    _network_election_refuse_reason_unknown_stranger,  // March entry 9 "unknown-stranger"
    _network_election_refuse_reason_give_up,
    k_network_election_refuse_reason_count
};
#endif
