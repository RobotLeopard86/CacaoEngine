# Private headers SDK generation
module_private_name_mapping = {
    'core': 'Core-Private',
    'audio': 'Audio-Private',
    'graphics': 'Graphics-Private',
    'platform': 'Platform-Private',
    'game': 'Game-Private'
}
foreach mod, files : engine_private
    foreach p : files
        sdk_files += {'PRIVATE:' + fs.name(p.full_path()) + '@' + mod: fs.copyfile(p, install: false, build_subdir: module_private_name_mapping[mod])}
    endforeach
endforeach