import collections, argparse

def get_header_and_blocks(fname):
    # Read in data from the file
    try:
        with open(fname) as fin:
            data = fin.read().split()
    except:
        print("Couldn't open input file", fname)
        exit(1)

    # Separate the header and data
    header = data[:24]

    data = data[24:]

    # Create a data structure for storing blocks
    # and their data (size, content, length)
    blocks = collections.defaultdict(dict)

    # Offsets for each section within a block
    len_start, len_end = 0, 2
    addr_start, addr_end = 2, 6
    block_start = 6 

    i = 0
    while i < len(data):
        # Get the address as a string for use as dict key   
        address = ' '.join(data[i+addr_start:i+addr_end])

        # The image comes in little endian form, so we must
        # reverse the length bytes before converting to an int
        len_big_endian = data[i+1] + data[i]
        length = int(len_big_endian, 16)

        # If length of the next block is 0, then we've reached the end of the file
        if length == 0:
            break

        # As array is in bytes, but length refers to the number of 
        # 16-bit words, we must multiply by 2 for proper indexing
        block_len = length * 2

        # Store relevant data into the dict
        block_data = data[i+block_start:i+block_start+block_len]
        blocks[address]['length'] = length
        blocks[address]['data'] = block_data
        
        # Increment by the total size of the block
        total_length = block_start + block_len
        i += total_length
    
    # Extract the footer of the data now that i is at the
    # end of the array
    footer = data[i:]
    
    return header, blocks, footer

def move_cmac(blocks, cmac_addr, codestart_addr):
    if cmac_addr not in blocks:
        print("CMAC address", cmac_addr, "is not a valid block")
        exit(2)
    if codestart_addr not in blocks:
        print("Codestart address", codestart_addr, "is not a valid block")
        exit(3)

    # Add the CMAC key to the codestart data section
    blocks[codestart_addr]['data'] += blocks[cmac_addr]['data']

    # Update the codestart length to match its new data
    blocks[codestart_addr]['length'] += blocks[cmac_addr]['length']

    # Remove the old CMAC block entry after merging
    del blocks[cmac_addr]

def write_header_and_blocks(header, blocks, footer, fname):
    with open(fname, 'w') as fout:
        # Write the header, skipping the $AXXXXX tag
        fout.write(header[0] + '\n')
        fout.write(' '.join(header[2:]) + '\n')

        # Write each block to the file
        for addr, block in blocks.items():
            # Reformat the block length as a little
            # endian hex number
            size = f"{block['length']:04X}"
            size = ' '.join([size[2:], size[:2]])
            
            # Merge block data into a single string
            data = size + ' ' + addr + ' ' + ' '.join(block['data'])
            
            # Write the block data to the file with a
            # max line width of 72
            line_width = 72
            while data:
                fout.write(data[:line_width] + '\n')
                data = data[line_width:]
        
        # Write the terminating 0-length block
        fout.write(footer[0] + ' ' + footer[1] + '\n')

        # If this is an image file, append the remaining
        # data with a max width of 72
        if len(footer) > 3:
            footer_text = ' '.join(footer[3:-1])
            while footer_text:
                upper = min(len(footer_text), 72)
                fout.write(footer_text[:upper] + '\n')
                footer_text = footer_text[upper:]

        # Write the terminating character
        fout.write(footer[-1])

if __name__ == '__main__':

    parser = argparse.ArgumentParser()
    parser.add_argument('filename', help="Input file name")
    parser.add_argument('--cmac_addr', help='CMAC start address', default='08 00 02 00')
    parser.add_argument('--codestart_addr', help='Codestart start address', default='08 00 00 00')
    parser.add_argument('-o', '--out', dest='outfile', metavar="FILENAME", help="Output file name", default="out.txt")

    args = parser.parse_args()

    header, blocks, footer = get_header_and_blocks(args.filename)

    move_cmac(blocks, args.cmac_addr, args.codestart_addr)

    write_header_and_blocks(header, blocks, footer, args.outfile)