all: 
	$(MAKE) -C mySimpleComputer
	$(MAKE) -C myTerm
	$(MAKE) -C myBigChars
	$(MAKE) -C myReadKey
	$(MAKE) -C console
format:
	$(MAKE) format -C mySimpleComputer
	$(MAKE) format -C myTerm
	$(MAKE) format -C myBigChars
	$(MAKE) format -C myReadKey
	$(MAKE) format -C console
	$(MAKE) format -C include
run:
	$(MAKE) run -C console
clean:
	$(MAKE) clean -C mySimpleComputer
	$(MAKE) clean -C myTerm
	$(MAKE) clean -C myBigChars
	$(MAKE) clean -C myReadKey
	$(MAKE) clean -C console
	

