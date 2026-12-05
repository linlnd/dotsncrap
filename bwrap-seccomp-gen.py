#!/usr/bin/python3 -W default

import seccomp, errno

def parse_args():
    import argparse
    p = argparse.ArgumentParser()
    p.add_argument('-l', '--log', action='store_true')
    p.add_argument('--outfile', default='.seccomp-filter')
    x = p.parse_args()
    return x
args = parse_args()

EPERM = seccomp.ERRNO(errno.EPERM)
ENOSYS = seccomp.ERRNO(errno.ENOSYS)

SYSCALLS = {
    EPERM: {
        # dmesg
        'syslog',
        # accounting, quota
        'acct', 'quotactl',
        # kernel keyring
        'add_key', 'keyctl', 'request_key',
        # vm/numa
        'mbind', 'move_pages', 'migrate_pages', 'get_mempolicy', 'set_mempolicy',
        # init/module
        'kexec_load', 'kexec_file_load', 'reboot', 'swapon', 'swapoff', 'init_module', 'finit_module', 'delete_module',

        # firefox/chrome: 'unshare', 'chroot', 'clone',
        'setns', 'mount', 'umount', 'umount2', 'pivot_root',
        'move_mount', 'open_tree', 'fsopen', 'fsconfig', 'fsmount', 'fspick', 'mount_setattr',

        'bpf', 'lookup_dcookie', 'perf_event_open', 'userfaultfd',
        'ptrace', 'process_vm_readv', 'process_vm_writev', 'kcmp', 'pidfd_getfd',
        'io_uring_setup', 'io_uring_enter', 'io_uring_register',
        'modify_ldt', 'iopl', 'ioperm', 'vm86', 'uselib',
    },
    ENOSYS: {
        'clone3' # tvinga fallback till clone()
    },
}

def addrules(f):
    for action, syscalls in SYSCALLS.items():
        for syscall in syscalls:
            try:
                f.add_rule(action, syscall)
            except RuntimeError:
                print('unknown syscall', syscall)

    # blocka ioctl tiocsti/tioclinux, trots CONFIG_LEGACY_TIOCSTI, --new-session osv
    f.add_rule(EPERM, "ioctl", seccomp.Arg(1, seccomp.MASKED_EQ, 0xFFFFFFFF, 0x5412))
    f.add_rule(EPERM, "ioctl", seccomp.Arg(1, seccomp.MASKED_EQ, 0xFFFFFFFF, 0x541C))


filter = seccomp.SyscallFilter(defaction=seccomp.LOG if args.log else seccomp.ALLOW)
addrules(filter)
filter.add_arch(seccomp.Arch.X86)
addrules(filter)

with open(args.outfile + '.bpf', 'wb') as fp:
    filter.export_bpf(fp)
with open(args.outfile + '.pfc', 'w') as fp:
    filter.export_pfc(fp)
