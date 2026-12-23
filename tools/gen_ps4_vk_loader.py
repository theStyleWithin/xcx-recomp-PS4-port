"""Writes runtime/platform/ps4_vk_loader.c: the Vulkan functions the runtime calls, for the PS4, where there is no
Vulkan loader and the driver (Mesa RADV) is linked into the game. Each one asks ps4-kit's display layer (which adds the
surface and swapchain to the driver, and passes everything else on to it) for the function and calls it.

    python tools/gen_ps4_vk_loader.py PATH/TO/vulkan/vulkan_core.h PATH/TO/vk_mem_alloc.h

The list is every command of the header that runtime/ or VMA names, so run it again after the runtime starts to use another.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / 'runtime' / 'platform' / 'ps4_vk_loader.c'
HAND = {'vkGetInstanceProcAddr', 'vkCreateInstance'}   # written out below


def commands(header):
    """{name: (return type, parameter text, argument names)}"""
    out = {}
    for ret, name, params in re.findall(r'VKAPI_ATTR\s+(\w[\w \*]*?)\s+VKAPI_CALL\s+(vk\w+)\s*\(([^;]*?)\);', header, re.S):
        params = ' '.join(params.split())
        args = [] if params == 'void' else [re.search(r'(\w+)\s*(\[[^\]]*\])*$', p).group(1) for p in params.split(',')]
        out[name] = (ret, params, args)
    return out


def used():
    """Identifiers in runtime/ that start with vk."""
    names = set()
    for p in (ROOT / 'runtime').rglob('*'):
        if p.suffix in {'.c', '.cpp', '.h', '.inc'} and not p.name.startswith('ps4') and 'third_party' not in p.parts:
            names.update(re.findall(r'\bvk[A-Z]\w+', p.read_text(encoding='utf-8', errors='replace')))
    # Dear ImGui's Vulkan back end calls Vulkan too
    for p in (ROOT / 'runtime' / 'third_party' / 'imgui').rglob('*vulkan*.cpp'):
        names.update(re.findall(r'\bvk[A-Z]\w+', p.read_text(encoding='utf-8', errors='replace')))
    return names


def main():
    cmds = commands(Path(sys.argv[1]).read_text(encoding='utf-8'))
    lines = ['// Written by tools/gen_ps4_vk_loader.py; do not edit.',
             '// The Vulkan functions the runtime calls, forwarded to the driver linked into the game. One instance.',
             '#include <vulkan/vulkan.h>', '',
             'void *ps4kit_vk_get_instance_proc_addr(void);   // ps4-kit (MIT), gpu/ps4_vk_wsi.cpp',
             'static VkInstance instance;', '',
             'VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vkGetInstanceProcAddr(VkInstance i, const char *name) {',
             '    return ((PFN_vkGetInstanceProcAddr)ps4kit_vk_get_instance_proc_addr())(i, name);', '}', '',
             'VKAPI_ATTR VkResult VKAPI_CALL vkCreateInstance(const VkInstanceCreateInfo *info, const VkAllocationCallbacks *alloc,',
             '                                                VkInstance *out) {',
             '    PFN_vkCreateInstance f = (PFN_vkCreateInstance)vkGetInstanceProcAddr(NULL, "vkCreateInstance");',
             '    VkResult r = f(info, alloc, out);',
             '    if (r == VK_SUCCESS) instance = *out;',
             '    return r;', '}', '']
    vma = set(re.findall(r'\bvk[A-Z]\w+', Path(sys.argv[2]).read_text(encoding='utf-8')))   # it takes them by name
    names = sorted(((used() | vma) & set(cmds)) - HAND)
    for name in names:
        ret, params, args = cmds[name]
        glob = name.startswith('vkEnumerateInstance')
        call = f'f({", ".join(args)})'
        lines += [f'VKAPI_ATTR {ret} VKAPI_CALL {name}({params}) {{',
                  f'    static PFN_{name} f;',
                  f'    if (!f) f = (PFN_{name})vkGetInstanceProcAddr({"NULL" if glob else "instance"}, "{name}");',
                  f'    {"" if ret == "void" else "return "}{call};', '}', '']
    OUT.write_text('\n'.join(lines), encoding='utf-8', newline='\n')
    print(f'{OUT.name}: {len(names) + len(HAND)} functions')


if __name__ == '__main__':
    main()
