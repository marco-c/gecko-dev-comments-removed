





use crate::values::animated::color::Color;
use crate::values::computed::length::Length;
use crate::values::computed::url::ComputedUrl;
use crate::values::computed::{Angle, NonNegativeLength, Number};
use crate::values::generics::effects::Filter as GenericFilter;
use crate::values::generics::effects::SimpleShadow as GenericSimpleShadow;


pub type AnimatedSimpleShadow = GenericSimpleShadow<Color, Length, NonNegativeLength>;


pub type AnimatedFilter = GenericFilter<Angle, Number, Length, AnimatedSimpleShadow, ComputedUrl>;
