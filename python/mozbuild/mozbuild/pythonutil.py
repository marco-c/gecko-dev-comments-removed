



import os
import sys


def iter_modules_in_path(*paths):
    """
    Yield the path of every current loaded module that lives in one of `paths`.
    """
    paths = tuple(os.path.abspath(os.path.normcase(p)) + os.sep for p in paths)
    for name, module in sys.modules.items():
        path = getattr(module, "__file__", None)
        if path is None:
            continue

        if path.endswith(".pyc"):
            path = path[:-1]

        path = os.path.abspath(os.path.normcase(path))
        if path.startswith(paths):
            yield path
