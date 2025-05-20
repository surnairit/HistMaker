def strip_filename(filename, suffix='.root'):
   """
   Extract the file name (without .root) from full path.
   
   Example:
   strip_filename("some/dirs/file.root")
   > "file"
   """
   while filename.find('/')>=0:
      filename = filename[filename.find('/')+1:]
   return filename[:-len(suffix)]
