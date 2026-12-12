# Files
 - Doc
   - README.md - The file you are reading right now.
 - Source
   - kjv.c - The app source file.
   - text.h/text.c - Includes the structural data for the kjv.
   - parse.h/parse.c - Includes methods to traverse the structural data and parse user strings into usable objects.
   - tests.c - Not yet created. This will be unit tests to ensure fidelity to the source text.
 - Other
   - kjv.txt - This is the original, unmodified text file this app is based on. It is not compiled into the app, but it is used in unit tests to ensure fidelity to the original text.