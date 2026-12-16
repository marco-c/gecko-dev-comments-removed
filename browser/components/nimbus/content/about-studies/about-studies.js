



"use strict";





const r = React.createElement;







function sendPageEvent(action, data) {
  const event = new CustomEvent("ShieldPageEvent", {
    bubbles: true,
    detail: { action, data },
  });
  document.dispatchEvent(event);
}

function readOptinParams() {
  let { searchParams } = new URL(location);
  return {
    slug: searchParams.get("optin_slug"),
    branch: searchParams.get("optin_branch"),
    collection: searchParams.get("optin_collection"),
    applyTargeting: !!searchParams.get("apply_targeting"),
  };
}






function initInfoBox({ learnMoreHref, studiesEnabled }) {
  document.l10n.setAttributes(
    document.getElementById("status-text"),
    studiesEnabled
      ? "about-studies-status-enabled"
      : "about-studies-status-disabled"
  );

  document.getElementById("learn-more").href = learnMoreHref;

  document
    .getElementById("update-preferences")
    .addEventListener("click", () =>
      sendPageEvent("NavigateToDataPreferences")
    );
}





class OptInBoxContainer extends React.Component {
  constructor(props) {
    super(props);
    this.state = { optInMessage: null };
  }

  componentWillMount() {
    const optinParams = readOptinParams();
    if (optinParams.branch && optinParams.slug) {
      document.addEventListener("ReceiveRemoteValue:OptInMessage", this);
      sendPageEvent("ExperimentOptIn", optinParams);
    }
  }

  componentWillUnmount() {
    document.removeEventListener("ReceiveRemoteValue:OptInMessage", this);
  }

  handleEvent({ detail: value }) {
    this.setState({ optInMessage: value });
    document.removeEventListener("ReceiveRemoteValue:OptInMessage", this);
  }

  render() {
    const { optInMessage } = this.state;
    return optInMessage ? r(OptInBox, optInMessage) : null;
  }
}




function OptInBox({ error, message }) {
  return r(
    "div",
    { className: "opt-in-box" + (error ? " opt-in-error" : "") },
    message
  );
}





class StudyListContainer extends React.Component {
  constructor(props) {
    super(props);

    this.remoteValueNameMap = {
      MessagingSystemList: "experiments",
      ShieldLearnMoreHref: "learnMoreHref",
      StudiesEnabled: "studiesEnabled",
    };

    this.state = {};
    for (const stateName of Object.values(this.remoteValueNameMap)) {
      this.state[stateName] = null;
    }
  }

  componentWillMount() {
    for (const remoteName of Object.keys(this.remoteValueNameMap)) {
      document.addEventListener(`ReceiveRemoteValue:${remoteName}`, this);
      sendPageEvent(`GetRemoteValue:${remoteName}`);
    }
  }

  componentWillUnmount() {
    for (const remoteName of Object.keys(this.remoteValueNameMap)) {
      document.removeEventListener(`ReceiveRemoteValue:${remoteName}`, this);
    }
  }

  
  handleEvent({ type, detail: value }) {
    const prefix = "ReceiveRemoteValue:";
    const name = type.substring(prefix.length);
    this.setState({ [this.remoteValueNameMap[name]]: value });
  }

  render() {
    const {
      learnMoreHref,
      studiesEnabled,
      experiments,
    } = this.state;

    
    
    if (Object.values(this.state).some(v => v === null)) {
      return null;
    }

    if (!this._infoBoxInitialized) {
      this._infoBoxInitialized = true;
      initInfoBox({ learnMoreHref, studiesEnabled });
    }

    return r(StudyList, { experiments });
  }
}




class StudyList extends React.Component {
  render() {
    const { experiments } = this.props;

    if (!experiments.length) {
      return r("p", {
        className: "study-list-info",
        "data-l10n-id": "about-studies-list-no-studies",
      });
    }

    const activeStudies = [];
    const inactiveStudies = [];

    
    for (const study of experiments) {
      const clonedStudy = Object.assign({}, study, {
        sortDate: new Date(study.lastSeen),
      });
      if (!study.active) {
        inactiveStudies.push(clonedStudy);
      } else {
        activeStudies.push(clonedStudy);
      }
    }

    activeStudies.sort((a, b) => b.sortDate - a.sortDate);
    inactiveStudies.sort((a, b) => b.sortDate - a.sortDate);
    return r(
      "div",
      {},
      r("h2", { "data-l10n-id": "about-studies-list-active-title" }),
      r(
        "ul",
        { className: "study-list active-study-list" },
        activeStudies.map(study =>
          r(MessagingSystemListItem, {
            key: study.slug,
            study,
          })
        )
      ),
      r("h2", { "data-l10n-id": "about-studies-list-completed-title" }),
      r(
        "ul",
        { className: "study-list inactive-study-list" },
        inactiveStudies.map(study =>
          r(MessagingSystemListItem, {
            key: study.slug,
            study,
          })
        )
      )
    );
  }
}

class MessagingSystemListItem extends React.Component {
  constructor(props) {
    super(props);
    this.handleClickRemove = this.handleClickRemove.bind(this);
  }

  handleClickRemove() {
    sendPageEvent("RemoveMessagingSystemExperiment", {
      slug: this.props.study.slug,
    });
  }

  render() {
    const { study } = this.props;
    const userFacingName = study.userFacingName || study.slug;
    const userFacingDescription =
      study.userFacingDescription || "Nimbus experiment.";
    return r(
      "li",
      {
        className: `study nimbus${study.active ? "" : " disabled"}`,
        "data-study-slug": study.slug, 
      },
      r("div", { className: "study-icon" }, userFacingName.slice(0, 1)),
      r(
        "div",
        { className: "study-details" },
        r(
          "div",
          { className: "study-header" },
          r("span", { className: "study-name" }, userFacingName),
          r("span", {}, "\u2022"), 
          !study.isRollout && [
            r("span", { className: "study-branch-slug" }, study.branch.slug),
            r("span", {}, "\u2022"), 
          ],
          r("span", {
            className: "study-status",
            "data-l10n-id": study.active
              ? "about-studies-study-status-active"
              : "about-studies-study-status-complete",
          })
        ),
        r("div", { className: "study-description" }, userFacingDescription)
      ),
      r(
        "div",
        { className: "study-actions" },
        study.active &&
          r(
            "button",
            { className: "remove-button", onClick: this.handleClickRemove },
            r("div", {
              className: "button-box",
              "data-l10n-id": "about-studies-study-remove-button-label",
            })
          )
      )
    );
  }
}

ReactDOM.render(
  r(
    React.Fragment,
    {},
    r(OptInBoxContainer),
    r(StudyListContainer),
  ),
  document.getElementById("app")
);
