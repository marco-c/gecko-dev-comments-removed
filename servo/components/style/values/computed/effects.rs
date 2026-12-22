





use crate::values::computed::color::Color;
use crate::values::computed::length::{Length, NonNegativeLength};
use crate::values::computed::url::ComputedUrl;
use crate::values::computed::{Angle, Number};
use crate::values::generics::effects::BoxShadow as GenericBoxShadow;
use crate::values::generics::effects::Filter as GenericFilter;
use crate::values::generics::effects::SimpleShadow as GenericSimpleShadow;
pub use crate::values::specified::effects::Blend;


pub type BoxShadow = GenericBoxShadow<Color, Length, NonNegativeLength, Length>;


pub type Filter = GenericFilter<Angle, Number, Length, SimpleShadow, ComputedUrl>;


pub type SimpleShadow = GenericSimpleShadow<Color, Length, NonNegativeLength>;
