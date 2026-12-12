# Requirements
 - Requires GCC for compilation.

# Files
 - Source
   - kjv.c - The app source file.
   - text.h/text.c - Includes the structural data for the kjv.
   - parse.h/parse.c - Includes methods to traverse the structural data and parse user strings into usable objects.
   - tests.h - This is a standalone api for tests in c.
   - tests.c - This is a set of unit tests for the kjv app and internals. I should probably rename it to distinguish it from tests.h, which is just the API.
 - Other
   - kjv.txt - This is the original, unmodified text file this app is based on. It is not compiled into the app, but it is used in unit tests to ensure fidelity to the original text.
   - Various files for building and revision control. You should know what these are.