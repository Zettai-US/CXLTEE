#!/usr/bin/env python3
"""Check native selector source wiring, not vendor-top elaboration or boot."""
from pathlib import Path
import argparse
import json
import re

ROOT = Path(__file__).resolve().parents[1]
TOP = ROOT / 'hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv'
ENDPOINT = TOP.with_name('cxltee_native_hdm_endpoint.sv')


def select(source: str, native: bool | str) -> str:
    """Resolve native profile directives, including nested owner/HDM selectors.

    Other project directives remain in the result for existing source audits.
    This is deliberately not a replacement for vendor preprocessing/elaboration.
    """
    known = {'CXLTEE_NATIVE_BOARD_SIM', 'CXLTEE_NATIVE_BOARD_MMIO', 'CXLTEE_NATIVE_HDM0'}
    defines = set()
    if native is True or native in ('sim', 'both'):
        defines.add('CXLTEE_NATIVE_BOARD_SIM')
    if native in ('mmio', 'both'):
        defines.add('CXLTEE_NATIVE_BOARD_MMIO')
    stack, output, active = [], [], True
    for line in source.splitlines(keepends=True):
        directive = re.match(r'\s*`(ifdef|ifndef|elsif|else|endif|define|undef)\b\s*(\w*)', line)
        if not directive:
            if active:
                output.append(line)
            continue
        op, macro = directive.groups()
        if op in ('ifdef', 'ifndef'):
            controlled = macro in known
            enabled = macro in defines if op == 'ifdef' else macro not in defines
            stack.append((active, controlled, enabled))
            active = active and (enabled if controlled else True)
            if not controlled and active:
                output.append(line)
        elif op in ('else', 'elsif'):
            parent, controlled, taken = stack[-1]
            enabled = not taken and (op == 'else' or macro in defines)
            active = parent and (enabled if controlled else True)
            stack[-1] = (parent, controlled, taken or enabled)
            if not controlled and active:
                output.append(line)
        elif op == 'endif':
            parent, controlled, _ = stack.pop()
            if not controlled and parent:
                output.append(line)
            active = parent
        elif macro in known:
            if active:
                if op == 'define':
                    defines.add(macro)
                else:
                    defines.discard(macro)
        elif active:
            output.append(line)
    if stack:
        raise ValueError('unbalanced project directives')
    return ''.join(output)


def _pins(source: str, instance: str) -> dict[str, str]:
    """Read named pin expressions with balanced parentheses, rejecting duplicates."""
    source = re.sub(r'//[^\n]*|/\*.*?\*/', '', source, flags=re.S)
    match = re.search(r'\b' + re.escape(instance) + r'\s*\((.*?)\);', source, re.S)
    if not match:
        return {}
    body, result, offset = match[1], {}, 0
    while found := re.search(r'\.(\w+)\s*\(', body[offset:]):
        name = found[1]
        begin = offset + found.end()
        pos, depth = begin, 1
        while pos < len(body) and depth:
            depth += (body[pos] == '(') - (body[pos] == ')')
            pos += 1
        if depth or name in result:
            return {}
        result[name] = re.sub(r'\s+', '', body[begin:pos-1])
        offset = pos
    return result


def check(source: str) -> list[str]:
    errors = []
    def need(condition, message):
        if not condition:
            errors.append(message)
    need(not re.search(r'`define\s+CXLTEE_NATIVE_BOARD_SIM', source), 'native selector must be default off')
    legacy = select(source, False)
    default = re.sub(r'\s+', '', legacy)
    need('native_sim_' not in legacy, 'trusted simulation interface leaked into default profile')
    need('u_hdm0_native_endpoint' not in legacy and 'u_native_two_channel_mc' not in legacy,
         'default legacy profile contains native data owners')
    for c in range(2):
        instance = f'u_hdm{c}_secure_writer'
        pins = _pins(legacy, instance)
        need(legacy.count(instance) == 1 and bool(pins), f'default HDM{c} writer missing or duplicated')
        for name in ['awvalid', 'wvalid', 'wdata', 'awaddr', 'awid', 'awlen', 'bready']:
            need(pins.get('m_'+name) == f'mc_ip2hdm_{name}[{c}]', f'default MC{c} writer {name} changed')
        for name in ['awready','wready','bvalid','bid','bresp']:
            need(pins.get('m_'+name) == f'mc_hdm2ip_{name}[{c}]', f'default MC{c} response {name} changed')
    need('NATIVE_MMIO_ENABLED=1\'b0;' in default, 'default profile enables native MMIO')
    need('CXLTEE_NATIVE_BOARD_SIM_AND_MMIO_ARE_MUTUALLY_EXCLUSIVE' in select(source, 'both'),
         'simultaneous trusted owners must fail elaboration')
    write_names = ['awvalid','awready','awid','awaddr','awlen','awsize','awburst',
                   'wvalid','wready','wdata','wstrb','wlast','bvalid','bready','bid','bresp']
    read_names = ['arvalid','arready','arid','araddr','arlen','arregion','aruser','arsize',
                  'arburst','arprot','arqos','arcache','arlock','rready','rvalid','rid',
                  'rdata','rresp','rlast','ruser']
    for profile in (True, 'mmio'):
        selected = select(source, profile)
        compact = re.sub(r'\s+', '', selected)
        endpoint = _pins(selected, 'u_hdm0_native_endpoint')
        router = _pins(selected, 'u_native_two_channel_mc')
        need(compact.count('cxltee_native_striped_hdm_endpointu_hdm0_native_endpoint(') == 1,
             'native profile must select one striped endpoint')
        need(compact.count('cxltee_native_two_channel_mcu_native_two_channel_mc(') == 1,
             'native profile must select one two-channel MC arbiter')
        need('u_hdm0_secure_writer' not in selected and 'u_hdm1_secure_writer' not in selected,
             'native profile retains a legacy writer owner')
        need('MCTOP_MC_CHANNEL!=2' in compact and 'CXLTEE_NATIVE_REQUIRES_TWO_CHANNELS' in compact,
             'native profile must reject a non-two-channel vendor configuration')
        for name in write_names:
            need(endpoint.get('s_'+name) == '{secure_wr1_'+name+',secure_wr_'+name+'}',
                 f'native input must bind both channels for {name}')
            need(endpoint.get('m_'+name) == 'native_mc_'+name and
                 router.get('s_'+name) == 'native_mc_'+name,
                 f'endpoint-to-router write connection missing {name}')
            prefix = 'mc_hdm2ip_' if name in ['awready','wready','bvalid','bid','bresp'] else 'mc_ip2hdm_'
            need(router.get('m_'+name) == prefix+name,
                 f'native MC vector connection missing {name}')
        for name in read_names:
            need(router.get('r_'+name) == 'native_rd_'+name,
                 f'admitted reads bypass or disconnect MC arbitration: {name}')
            prefix = 'mc_hdm2ip_' if name in ['arready','rvalid','rid','rdata','rresp','rlast','ruser'] else 'mc_ip2hdm_'
            need(router.get('m_'+name) == prefix+name,
                 f'native MC read vector disconnected: {name}')
        for c in range(2):
            gate = _pins(selected, f'u_hdm{c}_admission')
            prefix = 'secure_wr1_' if c else 'secure_wr_'
            for name in write_names:
                need(gate.get('m_'+name) == prefix+name,
                     f'gate {c} native write custody disconnected: {name}')
            policy_prefix = 'iopmp1_' if c else 'iopmp_'
            for direction in ('write','read'):
                need(gate.get(direction+'_decision_valid') == policy_prefix+direction+'_decision_valid_cxl' and
                     gate.get(direction+'_decision_grant') == policy_prefix+direction+'_grant_cxl',
                     f'gate {c} {direction} admission must use its captured IOPMP decision')
            guard_reset = f'hdm{c}_guard_rst_n_sync'
            need(gate.get('clk') == 'ip2hdm_clk' and gate.get('rst_n') == guard_reset,
                 f'gate {c} clock/reset changed')
            reset = _pins(selected, f'u_rst_sync_hdm{c}_guard')
            need(reset == {'clk': 'ip2hdm_clk', 'rst_n_async': 'ip2hdm_reset_n',
                           'rst_n_sync': guard_reset},
                 f'gate {c} reset must derive from the physical HDM reset in its own clock domain')
            for name in read_names:
                need(gate.get('m_'+name) == f'native_rd_{name}[{c}]',
                     f'gate {c} admitted read {name} bypasses arbiter')
            need(gate.get('write_busy') == f'native_ingress_write_pending[{c}]' and
                 gate.get('read_busy') == f'native_ingress_read_pending[{c}]',
                 f'gate {c} accepted obligations omitted from busy')
            for direction in ('read','write'):
                policy = _pins(selected, f'u_hdm{c}_{direction}_iopmp')
                need(policy.get('keyed') == 'hdm0_profile_keyed',
                     f'HDM{c} {direction} IOPMP must use shared native authority')
                need(policy.get('clk') == 'ip2hdm_clk' and policy.get('rst_n') == guard_reset,
                     f'HDM{c} {direction} IOPMP and admission must share their guard reset')
        for name, expression in {
            'cfg_clk':'sys_clk','cfg_rst_n':'sys_rst_n_sync','hdm_clk':'ip2hdm_clk',
            'hdm_rst_n':'secure_writer_rst_n_sync','external_revoke':'native_board_revoke',
            'admission_enable':'native_board_admit','authority_valid':'native_board_authority',
            'cleanup_done':'native_board_cleanup','error_status':'native_board_error',
            'busy':'native_endpoint_busy','ingress_write_pending':'native_ingress_write_pending',
            'transport_busy':'native_mc_busy||(|native_ingress_read_pending)',
        }.items():
            need(endpoint.get(name) == expression, f'native control/lifecycle connection missing {name}')
        need(router.get('clk') == 'ip2hdm_clk' and router.get('rst_n') == 'secure_writer_rst_n_sync' and
             router.get('busy') == 'native_mc_busy' and router.get('protocol_error') == 'native_mc_protocol_error',
             'MC arbiter clock/reset/busy/fault disconnected')
        need('assignsecure_writer_busy_cxl=native_endpoint_busy||native_mc_busy||(|native_ingress_write_pending)||(|native_ingress_read_pending);' in compact and
             'assignsecure_writer1_busy_cxl=secure_writer_busy_cxl;' in compact,
             'two-channel transport obligations omitted from board busy')
        need('assignnative_board_revoke=secure_session_revoke_cxl||secure_zeroize_cxl||native_lifecycle_close_cxl||native_mc_protocol_error;' in compact,
             'native revoke must include lifecycle closure and MC protocol fault')
        need('.native_lifecycle_close_cxl(native_lifecycle_close_cxl)' in compact and
             '.native_admission_open_cxl(native_admission_open_cxl)' in compact and
             'assignnative_board_admit=secure_bulk_enable_cxl&&secure_session_valid_cxl&&!secure_zeroize_cxl&&native_admission_open_cxl&&!iopmp_mirror_overflow_cxl;' in compact,
             'native admission and lifecycle closure must come from the teardown boundary')
        need('assignsecure_writer_error_status={16\'b0,(native_board_error|(native_mc_protocol_error?8\'h20:8\'h00))};' in compact,
             'native error status must explicitly extend 8-bit error and MC fault')
        need('if(cxl_local_close&&native_board_cleanup&&!secure_writer_busy_cxl&&!native_board_authority)' in compact,
             'native lifecycle acknowledgment bypasses complete drain/scrub')
        for c in range(2):
            need(compact.count(f'writer{c}_lifecycle_done<=1\'b1;') == 1 and
                 compact.count(f'writer{c}_lifecycle_ack_epoch<=teardown_epoch_cxl;') == 1,
                 f'HDM{c} lifecycle acknowledgment missing or duplicated')
        need('assignhdm0_profile_keyed=native_board_authority;' in compact and
             compact.count('.keyed(hdm0_profile_keyed)') == 4,
             'both channels must use actual native authority')
        need('assignsecure_session_crypto_ready_cxl=native_board_authority;' in compact and
             'assignsecure_session1_crypto_ready_cxl=native_board_authority;' in compact,
             'both native crypto-ready owners must derive from shared authority')
        for sideband in ['awprot','awqos','awcache','awlock','awregion','awuser','wuser']:
            need(f"assignmc_ip2hdm_{sideband}='0;" in compact,
                 f'native MC sideband {sideband} must be explicit for both channels')
        if profile == 'mmio':
            need('native_sim_' not in selected, 'simulation owner leaked into hardware profile')
            owner='native_cfg_'
            need('NATIVE_MMIO_ENABLED=1\'b1;' in compact and '.NATIVE_MMIO_ENABLE(NATIVE_MMIO_ENABLED)' in compact,
                 'hardware native profile must enable protected MMIO')
        else:
            owner='native_sim_cfg_'
            need('NATIVE_MMIO_ENABLED=1\'b0;' in compact, 'simulation profile enables native MMIO')
        for name in ['write','read','address','writedata','byteenable','ready','readdata']:
            need(endpoint.get('cfg_'+name) == owner+name, f'protected owner cfg {name} disconnected')
            if profile == 'mmio':
                need(compact.count(f'.native_cfg_{name}(native_cfg_{name})') == 1,
                     f'Rocket protected cfg {name} disconnected')
    for selected in (legacy, select(source, True), select(source, 'mmio')):
        compact=re.sub(r'\s+', '', selected)
        need(not re.search(r'assignmc_ip2hdm_(?:awvalid|wvalid|wdata)',compact),
             'direct raw physical MC write bypass')
    return errors


def check_endpoint(source: str) -> list[str]:
    """Pin the unchanged independent writer to the coupled board adapter."""
    compact = re.sub(r'\s+', '', re.sub(r'//[^\n]*|/\*.*?\*/', '', source, flags=re.S))
    errors = []
    def need(condition, message):
        if not condition:
            errors.append(message)
    writer = re.search(r'\bwriter\((.*?)\);', source, re.S)
    adapter = re.search(r'\bu_native_mc_write_adapter\((.*?)\);', source, re.S)
    need(writer is not None, 'native writer instance missing')
    need(adapter is not None and compact.count('cxltee_native_mc_write_adapteru_native_mc_write_adapter(') == 1,
         'native MC adapter must be instantiated exactly once')
    if writer and adapter:
        w = re.sub(r'\s+', '', writer[1])
        a = re.sub(r'\s+', '', adapter[1])
        ports = ['awid', 'awaddr', 'awsize', 'awburst', 'awvalid', 'awready',
                 'wdata', 'wstrb', 'wlast', 'wvalid', 'wready', 'bid', 'bresp', 'bvalid', 'bready']
        for port in ports:
            need(f'.m_{port}(writer_{port})' in w, f'writer MC adapter connection missing {port}')
            need(f'.s_{port}(writer_{port})' in a, f'adapter writer connection missing {port}')
            need(re.search(r'\.m_' + port + r'(?:,|$)', a) is not None,
                 f'adapter downstream connection missing {port}')
        need('.m_awlen(awlen8)' in w and ".s_awlen({2'b0,awlen8})" in a and '.m_awlen,' in a,
             'native 10-bit MC AWLEN conversion disconnected')
        need('.clk(hdm_clk)' in a and '.rst_n(reset_n)' in a and '.busy(mc_write_busy)' in a,
             'native MC adapter clock/reset/busy disconnected')
    busy = re.search(r'assignbusy=(.*?);', compact)
    expected_busy = {'active', 'transport_busy', 'ingress_write_pending', 'state!=WAIT_AW', 'mc_write_busy'}
    need(busy is not None and set(busy[1].split('||')) == expected_busy and len(busy[1].split('||')) == len(expected_busy),
         'adapter or external transport occupancy omitted from native busy')
    cleanup = re.search(r'assigndatapath_cleanup=(.*?);', compact)
    expected_cleanup = {'!active', '!transport_busy', '!ingress_write_pending', 'state==WAIT_AW', 'wcleanup', 'pcr', '!mc_write_busy'}
    need(cleanup is not None and set(cleanup[1].split('&&')) == expected_cleanup and len(cleanup[1].split('&&')) == len(expected_cleanup),
         'adapter or external transport occupancy omitted from native cleanup')
    need('wireabort_record=revoke||failed||ingress_record_abort;' in compact and
         '.record_abort(failed||ingress_record_abort)' in compact,
         'collector abort must fail both scalar producer and writer')
    need('assigningress_context_active=active;' in compact and 'assigningress_context_addr=ia[51:0];' in compact,
         'collector context must derive from captured trusted reservation')
    need(not re.search(r'assignm_(?:aw|w|b)\w*=', compact), 'direct endpoint MC adapter bypass')
    return errors


def endpoint_self_test(source: str) -> int:
    mutations = {
        'removed-adapter': source.replace('u_native_mc_write_adapter(', 'unconnected_adapter(', 1),
        'writer-data-bypass': source.replace('.m_wdata(writer_wdata)', '.m_wdata(m_wdata)', 1),
        'adapter-data-disconnected': source.replace('.s_wdata(writer_wdata)', ".s_wdata(512'b0)", 1),
        'adapter-downstream-disconnected': source.replace('.m_awid,.m_awaddr,.m_awlen,', '.m_awid,.m_awaddr(),.m_awlen,', 1),
        'adapter-response-forged': source.replace('.m_bid,.m_bresp,.m_bvalid,.m_bready);', ".m_bid,.m_bresp(2'b0),.m_bvalid,.m_bready);", 1),
        'adapter-busy-disconnected': source.replace('.busy(mc_write_busy)', '.busy()', 1),
        'adapter-busy-ignored': source.replace('state!=WAIT_AW||mc_write_busy;', 'state!=WAIT_AW;', 1),
        'adapter-cleanup-ignored': source.replace('wcleanup&&pcr&&!mc_write_busy;', 'wcleanup&&pcr;', 1),
        'transport-busy-ignored': source.replace('active||transport_busy||', 'active||', 1),
        'transport-cleanup-ignored': source.replace('!active&&!transport_busy&&', '!active&&', 1),
        'collector-abort-disconnected': source.replace('revoke||failed||ingress_record_abort;', 'revoke||failed;', 1),
        'collector-context-forged': source.replace('assign ingress_context_active=active;', "assign ingress_context_active=1'b1;", 1),
        'adapter-reset-on-revoke': source.replace('.rst_n(reset_n),.busy(mc_write_busy)', '.rst_n(reset_n&&!revoke),.busy(mc_write_busy)', 1),
    }
    for name, mutated in mutations.items():
        if mutated == source or not check_endpoint(mutated):
            raise AssertionError(f'checker missed deliberate {name} mutation')
    return len(mutations)


def self_test(source: str) -> int:
    mutations = {
        'default-on': ('', '`define CXLTEE_NATIVE_BOARD_SIM\n'),
        'hardware-sim-owner': ('.cfg_write(native_cfg_write)', '.cfg_write(native_sim_cfg_write)'),
        'hardware-mmio-disabled': ("NATIVE_MMIO_ENABLED=1'b1;", "NATIVE_MMIO_ENABLED=1'b0;"),
        'dual-owner-permitted': ('CXLTEE_NATIVE_BOARD_SIM_AND_MMIO_ARE_MUTUALLY_EXCLUSIVE','wrongly_accepted_owners'),
        'MC0-legacy-address': ('.m_awaddr               (mc_ip2hdm_awaddr[0])','.m_awaddr               (mc_ip2hdm_awaddr[1])'),
        'native-channel1-input-lost': ('.s_awaddr({secure_wr1_awaddr, secure_wr_awaddr})','.s_awaddr({secure_wr_awaddr, secure_wr_awaddr})'),
        'native-physical-address-disconnected': ('.m_awaddr(mc_ip2hdm_awaddr)','.m_awaddr()'),
        'native-read-bypass': ('.r_arvalid(native_rd_arvalid)','.r_arvalid(mc_ip2hdm_arvalid)'),
        'native-gate1-read-bypass': ('(native_rd_arvalid[1])','(mc_ip2hdm_arvalid[1])'),
        'native-gate1-write-disconnected': ('(secure_wr1_awvalid)', '(secure_wr_awvalid)'),
        'native-gate1-policy-bypass': ('(iopmp1_write_grant_cxl)', "(1'b1)"),
        'native-gate1-write-custody-lost': ('(native_ingress_write_pending[1])','()'),
        'native-gate1-read-custody-lost': ('(native_ingress_read_pending[1])','()'),
        'native-router-reset': ('.clk(ip2hdm_clk), .rst_n(secure_writer_rst_n_sync)', '.clk(ip2hdm_clk), .rst_n(sys_rst_n_sync)'),
        'native-router-error-ignored': ('|| native_mc_protocol_error;', ';'),
        'native-router-busy-ignored': ('native_endpoint_busy || native_mc_busy ||','native_endpoint_busy ||'),
        'cleanup-forgery': ('cxl_local_close && native_board_cleanup &&', "cxl_local_close && 1'b1 &&"),
        'cleanup-authority-ignore': ('!secure_writer_busy_cxl && !native_board_authority)', '!secure_writer_busy_cxl)'),
        'authority-oracle': ('assign hdm0_profile_keyed = native_board_authority;', "assign hdm0_profile_keyed = 1'b1;"),
        'pending-disconnected': ('.ingress_write_pending(native_ingress_write_pending)', ".ingress_write_pending(2'b0)"),
        'error-width-direct': ('.error_status(native_board_error)', '.error_status(secure_writer_error_status)'),
        'idle-close-ignored': ('secure_zeroize_cxl || native_lifecycle_close_cxl || native_mc_protocol_error;', 'secure_zeroize_cxl || (native_lifecycle_close_cxl && secure_writer_busy_cxl) || native_mc_protocol_error;'),
        'lifecycle-output-disconnected': ('.native_lifecycle_close_cxl(native_lifecycle_close_cxl)', '.native_lifecycle_close_cxl()'),
        'admission-close-bypassed': ('native_admission_open_cxl && !iopmp_mirror_overflow_cxl;', "1'b1 && !iopmp_mirror_overflow_cxl;"),
        'revoke-disconnected': ('.external_revoke(native_board_revoke)', ".external_revoke(1'b0)"),
    }
    for c in range(2):
        mutations[f'guard{c}-wrong-reset-source'] = (
            f'reset_sync u_rst_sync_hdm{c}_guard (\n        .clk        (ip2hdm_clk),\n        .rst_n_async(ip2hdm_reset_n)',
            f'reset_sync u_rst_sync_hdm{c}_guard (\n        .clk        (ip2hdm_clk),\n        .rst_n_async(sys_rst_n_sync)')
        mutations[f'guard{c}-disconnected'] = (
            f'.rst_n_sync (hdm{c}_guard_rst_n_sync)', '.rst_n_sync ()')
        mutations[f'gate{c}-wrong-reset'] = (
            f'.rst_n                  (hdm{c}_guard_rst_n_sync)',
            '.rst_n                  (cxl_rst_n_sync)')
    for name,(before,after) in mutations.items():
        if before:
            if before not in source:
                raise AssertionError(f'missing mutation anchor: {name}')
            mutated=source.replace(before,after,1)
        else:
            mutated=after+source
        if mutated==source or not check(mutated):
            raise AssertionError(f'checker missed deliberate {name} mutation')
    raw=source+'\nassign mc_ip2hdm_wdata[1] = secure_wr1_wdata;\n'
    if not check(raw):
        raise AssertionError('checker missed direct raw channel1 write')
    return len(mutations)+1


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--top', type=Path, default=TOP)
    parser.add_argument('--self-test', action='store_true')
    parser.add_argument('--endpoint', type=Path, default=ENDPOINT)
    args = parser.parse_args()
    source = args.top.read_text()
    errors = check(source) + check_endpoint(args.endpoint.read_text())
    qsf_defines = [str(p.relative_to(ROOT)) for p in (ROOT / 'hardware_test_design').glob('*.qsf')
                   if 'CXLTEE_NATIVE_BOARD_SIM' in p.read_text()]
    if qsf_defines:
        errors.append(f'native simulation selector found in QSF profiles: {qsf_defines}')
    if args.self_test:
        board_mutations = self_test(source)
        endpoint_mutations = endpoint_self_test(args.endpoint.read_text())
    print(json.dumps({'status': 'FAIL' if errors else 'PASS', 'errors': errors,
                      'mutation_checks': board_mutations + endpoint_mutations if args.self_test else 0,
                      'evidence': 'top source wiring only; not vendor elaboration, Rocket boot, or physical proof'}, indent=2))
    return bool(errors)


if __name__ == '__main__':
    raise SystemExit(main())
