# Intro
__This project is incomplete__

Below is a checklist of features I still need to implement before this is even functional:
 - Writing a system to take parsed references and output bible text.
 - Adding a system to take command line arguments (basically implementing the app logic).
 - Completing the unit test suite.
   - I want to write a test case that takes every verse in the app and compares it to the original kjv.txt to ensure fidelity.

Probably forgetting something. I'll update later.

# AI Statement
While some AI has been used in the development of this project, it is far from "vibe-coded". Despite the prevalancy of AI, some of us still enjoy the process of coding. I, for one, began my career before Chat GPT was even a thing. In college, I practiced writing code in notepad. Not notepad++ ... NOTEPAD! I guess I hated myself or something. Without even the convenience of syntax highlighting, I learned and refined my skills in C and C++.

Now with AI and the constant pressure from upper management to utilize it, the love I first had for coding has somewhat died. Thus, I set out on this project with the intention to rekindle the joy I once had when writing code char by char.

That doesn't mean I used no AI though. Let me explain.

Some extremely dull and boring tasks I offloaded to AI. For example, I can't even remember the last time I wrote a Makefile. I had AI gen the first version, and I updated it by hand after. I also used AI to write some unit tests since I don't care enough to think of every corner case. I also consulted AI with questions on how to use GCC features I had never used before (like constructor functions in the unit testing API), though I implemented the suggestions myself. I also was not against using AI autocomplete in vscode. However, the autocomplete stopped working after some time, so I ended up continuing writing 100% by hand. __Aside from the autocomplete and unit tests, absolutely no generative AI was used on the source itself__.

So yeah, lots of compile errors. Lots of gdb. Yes, many semicolons were forgotten and painstakenly tracked down.

_It was wonderful._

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
   - kjv.txt - This is the original, unmodified text file this app is based on. It is not compiled into the app, but it is used in unit tests to ensure fidelity to the original text. I did make one modification, which was changing the encoding as it was causing some issues in the unit tests.
   - Various files for building and revision control. You should know what these are.