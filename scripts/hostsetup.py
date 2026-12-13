#!/usr/bin/env python3

import pathlib
import shutil
import sys

# Get the list of required game host files
hostfiles = list(map(lambda p: pathlib.Path(p), pathlib.Path(sys.argv[1]).read_text(encoding='utf-8', errors='ignore').splitlines()))

# The host executable always has to be the first file listed
hostexe = hostfiles[0]

# Get the destination data
dest = pathlib.Path(sys.argv[2])
destexename = pathlib.PurePath(sys.argv[3]).name

# Remove the destination executable if it exists
if (dest / destexename).exists():
	(dest / destexename).unlink()

# Copy the host executable to the directory
shutil.copy2(hostexe, dest / destexename)
hostfiles.remove(hostexe)

# Copy all the other files
for file in hostfiles:
	if (dest / file.name).exists():
		(dest / file.name).unlink()
	shutil.copy2(file, dest / file.name)
