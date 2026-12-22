



use crate::FxHashMap;











use std::hash::Hash;

use crate::parser::{RelativeSelector, RelativeSelectorAnchorMatchesFeaturelessHost, SelectorKey};
use crate::{SelectorImpl, tree::OpaqueElement};


#[derive(Clone, Copy)]
pub enum RelativeSelectorCachedMatch {
    
    Matched,
    
    NotMatched,
}

impl RelativeSelectorCachedMatch {
    
    pub fn matched(&self) -> bool {
        matches!(*self, Self::Matched)
    }
}

#[derive(Clone, Copy, Hash, Eq, PartialEq)]
struct Key {
    element: OpaqueElement,
    selector: SelectorKey,
    featureless: RelativeSelectorAnchorMatchesFeaturelessHost,
}

impl Key {
    pub fn new<Impl: SelectorImpl>(
        element: OpaqueElement,
        selector: &RelativeSelector<Impl>,
        featureless: RelativeSelectorAnchorMatchesFeaturelessHost,
    ) -> Self {
        Key {
            element,
            selector: SelectorKey::new(&selector.selector),
            featureless,
        }
    }
}


#[derive(Default)]
pub struct RelativeSelectorCache {
    cache: FxHashMap<Key, RelativeSelectorCachedMatch>,
}

impl RelativeSelectorCache {
    
    pub fn add<Impl: SelectorImpl>(
        &mut self,
        anchor: OpaqueElement,
        selector: &RelativeSelector<Impl>,
        featureless: RelativeSelectorAnchorMatchesFeaturelessHost,
        matched: RelativeSelectorCachedMatch,
    ) {
        self.cache
            .insert(Key::new(anchor, selector, featureless), matched);
    }

    
    pub fn lookup<Impl: SelectorImpl>(
        &mut self,
        element: OpaqueElement,
        selector: &RelativeSelector<Impl>,
        featureless: RelativeSelectorAnchorMatchesFeaturelessHost,
    ) -> Option<RelativeSelectorCachedMatch> {
        self.cache
            .get(&Key::new(element, selector, featureless))
            .copied()
    }
}
