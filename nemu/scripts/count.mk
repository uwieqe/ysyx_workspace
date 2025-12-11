
.PHONY: count
count:
	@find include src -type f \( -name '*.c' -o -name '*.h' \) | xargs awk 'NF{t++} END{printf "total %d\n", t}' 
