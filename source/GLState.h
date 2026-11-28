// SPDX-License-Identifier: GPL-2.0-only
#pragma once

#include <FFGLSDK.h>

namespace resodoom
{

/**
	The GL state the presenter touches, captured on the way in and put back on
	the way out, whichever way out it is.

	**stagehand's Presenter does not restore, whatever its comments say.** Its
	Draw ends by setting the program, the vertex array and unit 0's texture to
	0, and then ENABLES blending with premultiplied "over" -- FFGL's default
	context has blending off, ONE/ZERO -- so every frame handed the host back a
	context that blends. Upload leaves GL_UNPACK_ALIGNMENT at 4, and
	SetSmoothing, which runs every frame including the ones with no picture,
	leaves the presenter's texture bound on unit 0. Resolume renders the rest
	of the composition with whatever it finds, so the symptom is somebody
	else's effect looking wrong, and nothing points here.

	Fixed here rather than in stagehand because that is a separate repository;
	the fix belongs there too, and this guard costs nothing once it is.

	Unit 0's binding is read with unit 0 active and the host's active unit put
	back last: the presenter always works on unit 0, so that is the binding it
	clobbers, whichever unit the host left active.
*/
class ScopedHostGLState
{
public:
	ScopedHostGLState()
	{
		glGetIntegerv( GL_CURRENT_PROGRAM, &mProgram );
		glGetIntegerv( GL_VERTEX_ARRAY_BINDING, &mVertexArray );
		glGetIntegerv( GL_ACTIVE_TEXTURE, &mActiveTexture );
		glActiveTexture( GL_TEXTURE0 );
		glGetIntegerv( GL_TEXTURE_BINDING_2D, &mTexture0 );
		mBlend = glIsEnabled( GL_BLEND );
		glGetIntegerv( GL_BLEND_SRC_RGB, &mBlendSrcRGB );
		glGetIntegerv( GL_BLEND_DST_RGB, &mBlendDstRGB );
		glGetIntegerv( GL_BLEND_SRC_ALPHA, &mBlendSrcAlpha );
		glGetIntegerv( GL_BLEND_DST_ALPHA, &mBlendDstAlpha );
		glGetIntegerv( GL_UNPACK_ALIGNMENT, &mUnpackAlignment );
	}

	~ScopedHostGLState()
	{
		glPixelStorei( GL_UNPACK_ALIGNMENT, mUnpackAlignment );
		glBlendFuncSeparate( GLenum( mBlendSrcRGB ), GLenum( mBlendDstRGB ),
							 GLenum( mBlendSrcAlpha ), GLenum( mBlendDstAlpha ) );
		if( mBlend )
			glEnable( GL_BLEND );
		else
			glDisable( GL_BLEND );
		glActiveTexture( GL_TEXTURE0 );
		glBindTexture( GL_TEXTURE_2D, GLuint( mTexture0 ) );
		glActiveTexture( GLenum( mActiveTexture ) );
		glBindVertexArray( GLuint( mVertexArray ) );
		glUseProgram( GLuint( mProgram ) );
	}

	ScopedHostGLState( const ScopedHostGLState& )            = delete;
	ScopedHostGLState& operator=( const ScopedHostGLState& ) = delete;

private:
	GLint     mProgram          = 0;
	GLint     mVertexArray      = 0;
	GLint     mActiveTexture    = GL_TEXTURE0;
	GLint     mTexture0         = 0;
	GLboolean mBlend            = GL_FALSE;
	GLint     mBlendSrcRGB      = GL_ONE;
	GLint     mBlendDstRGB      = GL_ZERO;
	GLint     mBlendSrcAlpha    = GL_ONE;
	GLint     mBlendDstAlpha    = GL_ZERO;
	GLint     mUnpackAlignment  = 4;
};

} // namespace resodoom
