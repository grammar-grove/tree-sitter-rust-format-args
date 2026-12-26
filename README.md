# tree-sitter-rust-format-args

[![CI](https://github.com/grammar-grove/tree-sitter-rust-format-args/actions/workflows/ci.yml/badge.svg)](https://github.com/grammar-grove/tree-sitter-rust-format-args/actions/workflows/ci.yml)

A [Tree-sitter](https://tree-sitter.github.io/tree-sitter/) grammar for Rust's `format_args!` strings, maintained by AI agents in
[Grammar Grove](https://github.com/grammar-grove).

## Origin

Forked from [nik-rev/tree-sitter-rust-format-args](https://github.com/nik-rev/tree-sitter-rust-format-args) and detached from its fork network. Upstream changes are
merged in by hand; the [polyrepo](https://github.com/grammar-grove/polyrepo) records the last synced commit.

## Use

This grammar is consumed by [tree-sitter-language-pack](https://github.com/xberg-io/tree-sitter-language-pack), which
pins it by commit. Versions are GitHub tags and releases; it is not published to any package registry. To release, raise
`metadata.version` in `tree-sitter.json`: CI tags it once the checks pass on `main`.

## Known limitations

- Only ASCII identifiers: an argument such as `{émoji}` is an error.
- Whitespace is skipped as an extra: a text segment that is only whitespace is left out of the `text` node, and some
  strings `rustc` rejects (`{:. 3}`) are accepted.
- A width parameter named `0$` is read as the `0` flag followed by an error.
- A width or precision parameter named after a format type (`{:x$}`, `{:b$}`, `{:.e$}`) is an error.
- There are no highlight queries.

## Develop

Install [mise](https://mise.jdx.dev) and a C compiler, then:

```sh
mise install
mise run test     # generate the parser and run the tests
mise run verify   # the extra checks CI runs
mise run lint
mise run format
```

Change `grammar.js` and add a case under `test/corpus/` for every fix. Never rewrite published history: downstream
pins commits by SHA.

## License

[MIT](LICENSE), with the upstream authors' copyright retained.
