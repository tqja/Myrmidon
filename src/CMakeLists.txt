add_library(myrmidon_engine STATIC
        Attacks.cpp    Attacks.h
        Evaluate.cpp   Evaluate.h
        MoveGen.cpp    MoveGen.h
        Position.cpp   Position.h
        Search.cpp     Search.h
        Zobrist.cpp    Zobrist.h
        Move.h         perft.h  types.h
)

target_include_directories(myrmidon_engine PUBLIC .)

# required for _pext_u64
target_compile_options(myrmidon_engine PUBLIC -mbmi2)
