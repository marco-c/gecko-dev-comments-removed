



import os

from taskgraph.loader.transform import loader as transform_loader
from taskgraph.util.yaml import load_yaml


def loader(kind, path, config, params, loaded_tasks, write_artifacts):
    """Load the task definitions of the kind named in `from-kind`, with its
    task defaults, so that the transforms of a kind can derive tasks from those
    of another one without copying their definitions."""
    from_kind = config["from-kind"]
    from_path = os.path.join(os.path.dirname(path), from_kind)
    yield from transform_loader(
        from_kind,
        from_path,
        load_yaml(from_path, "kind.yml"),
        params,
        loaded_tasks,
        write_artifacts,
    )
