






import os
import re
import shutil
import sys

import buildconfig
import fluent.syntax.ast as FTL
from fluent.syntax.parser import FluentParser






INI_KEYS = {
    "Title": "updater-window-title",
    "Info": "updater-installing-message",
    "MozillaMaintenanceDescription": "updater-maintenance-service-description",
}



WHITESPACE_RE = re.compile(r"\s+", re.ASCII)



CONTROL_CHARACTER_RE = re.compile(r"[\x00-\x08\x0b-\x1f\x7f]")

EN_US_FTL = os.path.abspath(
    os.path.join(os.path.dirname(__file__), "en-US", "updater", "updater.ftl")
)


class UnsupportedMessage(Exception):
    pass


class InvalidReference(Exception):
    pass


def parse_ftl(path, reference=False):
    """
    Returns a dict of Fluent messages by ID, or an empty dict if a localized
    file is missing.

    Parameters:
    path      - the path to the Fluent file
    reference - whether this is the en-US file, which must exist and be valid
    """
    if not os.path.isfile(path):
        if reference:
            raise InvalidReference(f"Missing en-US file: {path}")
        return {}
    with open(path, encoding="utf-8") as f:
        resource = FluentParser(with_spans=False).parse(f.read())
    if reference:
        for entry in resource.body:
            if isinstance(entry, FTL.Junk):
                error = entry.annotations[0].message if entry.annotations else ""
                content = entry.content.strip().splitlines()[0]
                raise InvalidReference(f"Invalid syntax in {path}: {error} ({content})")
    return {
        entry.id.name: entry
        for entry in resource.body
        if isinstance(entry, FTL.Message)
    }


def format_message(message, variables):
    """
    Returns the value of a Fluent message as a single line of text.

    Parameters:
    message   - the Fluent message
    variables - a dict of the values of the supported variables by name
    """
    if message.value is None:
        raise UnsupportedMessage(f"{message.id.name} has no value")
    text = ""
    for element in message.value.elements:
        if isinstance(element, FTL.TextElement):
            text += element.value
            continue
        expression = element.expression
        if isinstance(expression, FTL.StringLiteral):
            text += expression.parse()["value"]
        elif (
            isinstance(expression, FTL.VariableReference)
            and expression.id.name in variables
        ):
            text += variables[expression.id.name]
        else:
            raise UnsupportedMessage(
                f"{message.id.name} uses unsupported syntax: {type(expression).__name__}"
            )
    text = WHITESPACE_RE.sub(" ", text).strip(" ")
    if CONTROL_CHARACTER_RE.search(text):
        raise UnsupportedMessage(f"{message.id.name} contains control characters")
    if not text:
        raise UnsupportedMessage(f"{message.id.name} is empty")
    return text


def generate_ini_section(ftl, reference, variables):
    """
    Returns the [Strings] section of updater.ini, falling back to en-US for
    each message that is missing or unsupported in the localized file.

    Parameters:
    ftl       - the path to the localized updater.ftl
    reference - the path to the en-US updater.ftl
    variables - a dict of the values of the supported variables by name
    """
    reference_messages = parse_ftl(reference, reference=True)
    messages = {}
    if os.path.abspath(ftl) != os.path.abspath(reference):
        messages = parse_ftl(ftl)

    output = "[Strings]\n"
    for key, message_id in INI_KEYS.items():
        if message_id not in reference_messages:
            raise InvalidReference(f"Missing {message_id} in {reference}")
        try:
            value = format_message(reference_messages[message_id], variables)
        except UnsupportedMessage as e:
            raise InvalidReference(f"{reference}: {e}")
        if message_id in messages:
            try:
                value = format_message(messages[message_id], variables)
            except UnsupportedMessage as e:
                print(f"Warning: {ftl}: {e}", file=sys.stderr)
        output += f"{key}={value}\n"
    return output


def main(output, ftl, ini_append=None, locale=None):
    variables = {"BrandShortName": buildconfig.substs["MOZ_APP_DISPLAYNAME"]}
    
    
    output.write(generate_ini_section(ftl, EN_US_FTL, variables))

    if ini_append and buildconfig.substs["OS_TARGET"] == "WINNT":
        with open(ini_append, encoding="utf-8") as f:
            shutil.copyfileobj(f, output)

    
    
    return {EN_US_FTL}
