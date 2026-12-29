# Actual profile deck sprites and tile

The deck editor constructor owns four global `CSprite` members and one global
`CTile`; its record-display path accesses three of the sprites. `CSprite` has
nine virtual slots, not the eight-slot prefix used in the earlier view.
`CTile` has four slots and a nonvirtual texture wrapper. Target RTTI and vptr
publications identify both types.

`src/ui/profile/ProfileDeckConstructor.cpp` uses the real types and the signed-extent
`CTile::set_texture` wrapper at `0x004098B0` (37/37). The CTile relocation
anchor checks all 16 slot bytes. Using the `CSpriteBase` handle initializer
corrected 28 constructor bytes in five member-initialization sequences. It
left the later loop allocation unresolved at that checkpoint.

The final [constructor comparison](PROFILE_DECK_CONSTRUCTOR_2026_10_29.md)
closes that residual through the existing inline texture-load overload.
`CProfileDeckEdit::show_record` at `0x00448B40` is also exact (439/439 in
`exact-first-profile-deck-display`): class-typed record handles preserve its
optional sprite-texture call sequence. Neither result depends on the earlier
2,132-byte constructor or 440-byte display trials.
