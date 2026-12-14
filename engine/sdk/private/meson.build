# Private headers merged folder generation
foreach _, files : engine_private
    foreach p : files
        sdk_files += {fs.name(p.full_path()): fs.copyfile(p, install: false)}
    endforeach
endforeach