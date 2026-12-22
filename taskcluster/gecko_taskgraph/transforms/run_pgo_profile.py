


"""
Apply some defaults and minor modifications to the pgo jobs.
"""

import logging

from taskgraph.transforms.base import TransformSequence

logger = logging.getLogger(__name__)

transforms = TransformSequence()


@transforms.add
def run_profile_data(config, jobs):
    for job in jobs:
        build_platform = job["attributes"].get("build_platform")
        instr = "instrumented-build-{}".format(job["name"])
        if config.kind == "generate-cs-profile":
            
            
            instr = "cs-instrumented-build-{}".format(job["name"])
            job.setdefault("fetches", {})["generate-profile-{}".format(job["name"])] = [
                "profdata.tar.xz"
            ]
            job["worker"].setdefault("env", {})["MOZ_CS_PGO"] = "1"
        if "android" in build_platform:
            artifact = "geckoview-test_runner.apk"
        elif "macosx64" in build_platform:
            artifact = "target.dmg"
        elif "win" in build_platform:
            artifact = "target.zip"
        else:
            artifact = "target.tar.xz"
        job.setdefault("fetches", {})[instr] = [
            {"artifact": artifact, "extract": not artifact.endswith((".dmg", ".apk"))},
            "target.crashreporter-symbols.zip",
        ]
        yield job
