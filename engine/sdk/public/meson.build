# Public SDK generation
module_public_name_mapping = {
    'core': 'Core',
    'audio': 'Audio',
    'graphics': 'Graphics',
    'platform': 'Platform',
    'game': 'Game'
}
foreach mod, files : engine_public
    foreach p : files
        sdk_files += {fs.name(p.full_path()) + '@' + mod: fs.copyfile(p, install: true, install_dir: 'include' / 'Cacao', build_subdir: 'Cacao' / module_public_name_mapping[mod])}
    endforeach
endforeach