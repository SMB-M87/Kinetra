# Raw comments

Not published: comments that `tools/strip_comments.py --raw` removed from source, one file per source file. Kinetra's own (SMB-M87/Kinetra#438) are all taken in by its wiki pages and deleted (SMB-M87/Kinetra#440). A page issue explains on a page what still matters and then deletes the file; `check_docs.py --wiki` and `wiki_publish.py` skip `raw/`.

Kinetra-Lab's comments, removed by the same script in SMB-M87/Kinetra-Lab#1002 (pull request SMB-M87/Kinetra-Lab#1066), are at `raw/comments/lab/<source path>.md`, with their unit, ownership and precondition list in `raw/names-lab.md`.
